#define _POSIX_C_SOURCE 200809L
#include "ejad_server.h"
#include "ejad_approved_contracts.h"

#include <errno.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <linux/if.h>
#include <stddef.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

/* The approved host toolchain force-includes its contract header before this
 * translation unit. Declare the Linux POSIX clock ABI when feature-test macros
 * have already been consumed by that forced include. */
#ifndef CLOCK_MONOTONIC
#define CLOCK_MONOTONIC 1
extern int clock_gettime(int clock_id, struct timespec *tp);
#endif

#define NRC_GENERAL_REJECT 0x10U
#define NRC_SERVICE_UNSUPPORTED 0x11U
#define NRC_SUBFUNCTION_UNSUPPORTED 0x12U
#define NRC_LENGTH 0x13U
#define NRC_RESPONSE_TOO_LONG 0x14U
#define NRC_CONDITIONS 0x22U
#define NRC_SEQUENCE 0x24U
#define NRC_RANGE 0x31U
#define NRC_SECURITY_DENIED 0x33U
#define NRC_INVALID_KEY 0x35U
#define NRC_ATTEMPTS_EXCEEDED 0x36U
#define NRC_DELAY_NOT_EXPIRED 0x37U
#define NRC_SUBFUNCTION_SESSION 0x7EU
#define NRC_SERVICE_SESSION 0x7FU
#define NRC_MAX_FAILED_KEYS 3U
#define N_TIMEOUT_NS UINT64_C(1000000000)
#define DEFAULT_S3_NS UINT64_C(5000000000)
#define SECURITY_DELAY_NS UINT64_C(10000000000)
#define TX_STMIN_NS UINT64_C(5000000)

_Static_assert(F1A0_RECORD_LENGTH == 11U, "approved F1A0 record size");
_Static_assert(F1A0_UDS_RESPONSE_LENGTH == 14U, "approved F1A0 response size");
_Static_assert(EJAD_MAX_PDU == 4095U, "approved application PDU limit");

typedef struct {
    bool present;
    uint8_t mask;
    uint8_t demand;
    uint16_t rpm;
    int16_t temperature;
    uint16_t sequence;
    uint64_t acquired_ns;
} SyntheticSample;

static SyntheticSample synthetic_sample;
static uint64_t synthetic_generation;
static uint64_t monotonic_now_ns(void);

void ejad_synthetic_clear(void)
{
    (void)memset(&synthetic_sample, 0, sizeof(synthetic_sample));
    ++synthetic_generation;
}

void ejad_synthetic_set(uint8_t mask, uint8_t demand, uint16_t rpm,
                       int16_t temperature_deci_c, uint16_t sequence,
                       uint64_t acquisition_monotonic_ns)
{
    ++synthetic_generation;
    synthetic_sample.present = true;
    synthetic_sample.mask = mask;
    synthetic_sample.demand = demand;
    synthetic_sample.rpm = rpm;
    synthetic_sample.temperature = temperature_deci_c;
    synthetic_sample.sequence = sequence;
    synthetic_sample.acquired_ns = acquisition_monotonic_ns;
}

bool read_synthetic_observation(uint8_t *present_mask,
                                uint8_t *demand_percent,
                                uint16_t *rpm,
                                int16_t *temperature_deci_c,
                                uint16_t *sequence,
                                uint64_t *acquisition_monotonic_ns)
{
    if (present_mask == NULL || demand_percent == NULL || rpm == NULL ||
        temperature_deci_c == NULL || sequence == NULL ||
        acquisition_monotonic_ns == NULL) {
        return false;
    }
    *present_mask = UINT8_C(0);
    *demand_percent = UINT8_C(0);
    *rpm = UINT16_C(0);
    *temperature_deci_c = INT16_C(0);
    *sequence = UINT16_C(0);
    *acquisition_monotonic_ns = UINT64_C(0);
    if (!synthetic_sample.present) {
        return false;
    }
    *present_mask = synthetic_sample.mask;
    *demand_percent = synthetic_sample.demand;
    *rpm = synthetic_sample.rpm;
    *temperature_deci_c = synthetic_sample.temperature;
    *sequence = synthetic_sample.sequence;
    *acquisition_monotonic_ns = synthetic_sample.acquired_ns;
    return true;
}

bool ejad_encode_f1a0_record(bool present, uint8_t mask, uint8_t demand,
                             uint16_t rpm, int16_t temperature_deci_c,
                             uint16_t sequence, uint8_t record[11])
{
    bool valid;
    uint8_t flags = (uint8_t)F1A0_SYNTHETIC_FLAG;
    if (record == NULL) {
        return false;
    }
    (void)memset(record, 0, (size_t)F1A0_RECORD_LENGTH);
    valid = present && mask == (uint8_t)OBS_PRESENT_REQUIRED_MASK &&
            demand <= UINT8_C(100) && rpm <= UINT16_C(5000) &&
            temperature_deci_c >= INT16_C(-400) &&
            temperature_deci_c <= INT16_C(1500);
    if (present) {
        flags = (uint8_t)(flags | (uint8_t)F1A0_PRESENT_FLAG);
    }
    if (valid) {
        flags = (uint8_t)(flags | (uint8_t)F1A0_VALID_FLAG);
        record[2] = demand;
        record[3] = (uint8_t)(rpm >> 8);
        record[4] = (uint8_t)rpm;
        record[5] = (uint8_t)((uint16_t)temperature_deci_c >> 8);
        record[6] = (uint8_t)temperature_deci_c;
        record[7] = (uint8_t)(sequence >> 8);
        record[8] = (uint8_t)sequence;
    }
    record[0] = (uint8_t)F1A0_VERSION;
    record[1] = flags;
    record[9] = UINT8_C(0xFF);
    record[10] = UINT8_C(0xFF);
    return true;
}

static uint16_t read_be16(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static uint32_t read_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void write_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static bool response_negative(uint8_t sid, uint8_t nrc, uint8_t *out,
                              size_t capacity, size_t *length)
{
    if (out == NULL || length == NULL || capacity < 3U) {
        return false;
    }
    out[0] = UINT8_C(0x7F);
    out[1] = sid;
    out[2] = nrc;
    *length = 3U;
    return true;
}

static bool permission(const EjadServer *s, uint8_t service)
{
    if (service == UINT8_C(0x10)) {
        return true;
    }
    if (service == UINT8_C(0x27)) {
        return s->session == UINT8_C(3);
    }
    if (service == UINT8_C(0x22)) {
        return true;
    }
    if (service == UINT8_C(0x31)) {
        return true; /* RID-specific session/security NRC order is in routine_service. */
    }
    return false;
}

static bool did_service(EjadServer *s, const uint8_t *req, size_t n,
                        uint8_t *out, size_t cap, size_t *out_n,
                        uint64_t now_ns)
{
    size_t count, i, used = 1U;
    bool any_supported = false;
    if (n < 3U || ((n - 1U) % 2U) != 0U || (n - 1U) / 2U > 256U) {
        return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
    }
    count = (n - 1U) / 2U;
    if (cap == 0U) return false;
    out[0] = UINT8_C(0x62);
    for (i = 0U; i < count; ++i) {
        uint16_t did = read_be16(&req[1U + i * 2U]);
        size_t need = 0U;
        uint8_t f1[11];
        bool present;
        uint8_t mask, demand;
        uint16_t rpm, sequence;
        int16_t temp;
        uint64_t acquired;
        if (did == UINT16_C(0xF190)) {
            static const uint8_t vin[17] = {
                'E','J','A','D','B','E','N','C','H','0','0','0','0','0','0','0','1'
            };
            need = 19U;
            if (used + need > cap || used + need > EJAD_MAX_PDU) {
                return response_negative(req[0], NRC_RESPONSE_TOO_LONG, out, cap, out_n);
            }
            out[used++] = UINT8_C(0xF1); out[used++] = UINT8_C(0x90);
            (void)memcpy(&out[used], vin, sizeof(vin)); used += sizeof(vin);
            any_supported = true;
        } else if (did == UINT16_C(0xF1A0)) {
            if (s->session != UINT8_C(3)) continue;
            if (!s->unlocked) return response_negative(req[0], NRC_SECURITY_DENIED, out, cap, out_n);
            present = read_synthetic_observation(&mask, &demand, &rpm, &temp,
                                                  &sequence, &acquired);
            (void)acquired;
            (void)ejad_encode_f1a0_record(present, mask, demand, rpm, temp, sequence, f1);
            need = 13U;
            if (used + need > cap || used + need > EJAD_MAX_PDU) {
                return response_negative(req[0], NRC_RESPONSE_TOO_LONG, out, cap, out_n);
            }
            out[used++] = UINT8_C(0xF1); out[used++] = UINT8_C(0xA0);
            (void)memcpy(&out[used], f1, sizeof(f1)); used += sizeof(f1);
            any_supported = true;
        }
        /* Unsupported DIDs are skipped; duplicates are kept in order. */
    }
    if (!any_supported) return response_negative(req[0], NRC_RANGE, out, cap, out_n);
    *out_n = used;
    (void)now_ns;
    return true;
}

static bool session_service(EjadServer *s, const uint8_t *req, size_t n,
                            uint8_t *out, size_t cap, size_t *out_n,
                            bool *suppressed, uint64_t now_ns)
{
    uint8_t sub, target;
    if (n != 2U) return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
    sub = req[1]; target = (uint8_t)(sub & UINT8_C(0x7F));
    if (target != UINT8_C(1) && target != UINT8_C(3))
        return response_negative(req[0], NRC_SUBFUNCTION_UNSUPPORTED, out, cap, out_n);
    *suppressed = (sub & UINT8_C(0x80)) != 0U;
    if (*suppressed) {
        { uint8_t old=s->session;s->session=target;s->unlocked=false;s->seed_pending=false;
          s->sum_active=false;s->fan_active=false;if(old!=target)s->fan_available=false;if(old==3U&&target!=3U)s->sum_available=false; }
        s->s3_deadline_ns = (target == 3U) ? now_ns + DEFAULT_S3_NS : 0U;
        if (target == 1U) { s->sum_active=false;s->sum_available=false;s->fan_active=false;s->fan_available=false; }
        *out_n = 0U; return true;
    }
    if (cap < 6U) return false;
    s->session_transition_pending=true;s->pending_session=target;
    /* Preserve the active demonstration delay and failure count across sessions. */
    out[0] = UINT8_C(0x50); out[1] = target;
    out[2] = UINT8_C(0x00); out[3] = UINT8_C(0x32);
    out[4] = UINT8_C(0x01); out[5] = UINT8_C(0xF4);
    *out_n = 6U; return true;
}

static bool security_service(EjadServer *s, const uint8_t *req, size_t n,
                             uint8_t *out, size_t cap, size_t *out_n,
                             uint64_t now_ns)
{
    uint8_t sub;
    if (n < 2U) return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
    sub = (uint8_t)(req[1] & UINT8_C(0x7F));
    /* A different sendKey while awaiting level 01 is a sequence error.
       Reserved types and unsupported seed requests still use NRC 12. */
    if (s->seed_pending && ((sub >= 0x04U && sub <= 0x42U && (sub & 1U) == 0U)
                            || sub == 0x60U))
        return response_negative(req[0], NRC_SEQUENCE, out, cap, out_n);
    if (sub != 1U && sub != 2U)
        return response_negative(req[0], NRC_SUBFUNCTION_UNSUPPORTED, out, cap, out_n);
    if (s->session != 3U) return response_negative(req[0], NRC_SUBFUNCTION_SESSION, out, cap, out_n);
    if (sub == 1U) {
        if (n != 2U) return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
        if (now_ns < s->lockout_until_ns) return response_negative(req[0], NRC_DELAY_NOT_EXPIRED, out, cap, out_n);
        if (s->unlocked) {
            if (cap < 6U) return false;
            out[0]=0x67U;out[1]=1U;out[2]=0U;out[3]=0U;out[4]=0U;out[5]=0U;*out_n=6U;return true;
        }
        s->seed = UINT32_C(0x01020304); s->seed_pending = true;
        if (cap < 6U) return false;
        out[0]=0x67U;out[1]=1U;write_be32(&out[2],s->seed);*out_n=6U;return true;
    }
    if (n != 6U) return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
    if (!s->seed_pending) return response_negative(req[0], NRC_SEQUENCE, out, cap, out_n);
    s->seed_pending = false;
    if (now_ns < s->lockout_until_ns) return response_negative(req[0], NRC_DELAY_NOT_EXPIRED, out, cap, out_n);
    if (read_be32(&req[2]) == (s->seed ^ UINT32_C(0xA5A5A5A5))) {
        s->unlocked = true; s->failed_keys = 0U;
        if (cap < 2U) return false;
        out[0]=0x67U;out[1]=2U;*out_n=2U;return true;
    }
    if (s->failed_keys < UINT8_MAX) ++s->failed_keys;
    if (s->failed_keys >= NRC_MAX_FAILED_KEYS) {
        s->lockout_until_ns = now_ns + SECURITY_DELAY_NS;
        return response_negative(req[0], NRC_ATTEMPTS_EXCEEDED, out, cap, out_n);
    }
    return response_negative(req[0], NRC_INVALID_KEY, out, cap, out_n);
}

static bool routine_service(EjadServer *s, const uint8_t *req, size_t n,
                            uint8_t *out, size_t cap, size_t *out_n)
{
    uint8_t control;
    uint16_t rid;
    if (n < 4U) return response_negative(req[0], NRC_LENGTH, out, cap, out_n);
    control=(uint8_t)(req[1]&0x7FU);rid=read_be16(&req[2]);
    if (rid != 0x0201U && rid != 0x0202U) return response_negative(req[0],NRC_RANGE,out,cap,out_n);
    if (s->session != 3U) return response_negative(req[0],NRC_RANGE,out,cap,out_n);
    if (!s->unlocked) return response_negative(req[0],NRC_SECURITY_DENIED,out,cap,out_n);
    if (control != 1U && control != 2U && control != 3U)
        return response_negative(req[0],NRC_SUBFUNCTION_UNSUPPORTED,out,cap,out_n);
    if (rid == 0x0201U) {
        if (control == 2U)
            return response_negative(req[0],NRC_SUBFUNCTION_UNSUPPORTED,out,cap,out_n);
        if (control==1U) {
            if (n!=8U) return response_negative(req[0],NRC_LENGTH,out,cap,out_n);
            if (s->sum_active) return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);
            s->sum_result=(uint32_t)read_be16(&req[4])+(uint32_t)read_be16(&req[6]);
            s->sum_active=true;s->sum_available=true;s->sum_active=false;
            if (cap < 4U) return false;
            out[0]=0x71U;out[1]=1U;out[2]=2U;out[3]=1U;*out_n=4U;return true;
        }
        if (n!=4U) return response_negative(req[0],NRC_LENGTH,out,cap,out_n);
        if(control==2U){
            if(!s->sum_active)return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);
            s->sum_active=false;if(cap<4U)return false;out[0]=0x71U;out[1]=2U;out[2]=2U;out[3]=1U;*out_n=4U;return true;
        }
        if(control==3U){
            if(!s->sum_available)return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);
            if (cap < 8U) return false;
            out[0]=0x71U;out[1]=3U;out[2]=2U;out[3]=1U;write_be32(&out[4],s->sum_result);*out_n=8U;return true;
        }
        return response_negative(req[0],NRC_SUBFUNCTION_UNSUPPORTED,out,cap,out_n);
    }
    if(control==1U){
        if(n!=5U)return response_negative(req[0],NRC_LENGTH,out,cap,out_n);
        if(s->fan_active)return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);
        if(req[4]>100U)return response_negative(req[0],NRC_RANGE,out,cap,out_n);
        uint8_t mask,demand;uint16_t rpm,sequence;int16_t temperature;uint64_t acquired;
        bool present=read_synthetic_observation(&mask,&demand,&rpm,&temperature,&sequence,&acquired);
        bool valid=present&&mask==(uint8_t)OBS_PRESENT_REQUIRED_MASK&&demand<=100U&&rpm<=5000U&&temperature>=-400&&temperature<=1500;
        s->fan_active=true;s->fan_available=true;s->fan_generation=synthetic_generation;
        s->fan_result[0]=req[4];
        if(valid){s->fan_result[1]=(uint8_t)(rpm>>8);s->fan_result[2]=(uint8_t)rpm;s->fan_result[3]=(uint8_t)((uint16_t)temperature>>8);s->fan_result[4]=(uint8_t)temperature;s->fan_result[5]=0x81U;}
        else{s->fan_result[1]=0U;s->fan_result[2]=0U;s->fan_result[3]=0U;s->fan_result[4]=0U;s->fan_result[5]=0x80U;}
        (void)sequence;(void)acquired;
    } else if(control==2U){
        if(n!=4U)return response_negative(req[0],NRC_LENGTH,out,cap,out_n);
        uint8_t mask,demand;uint16_t rpm,sequence;int16_t temperature;uint64_t acquired;
        bool present,valid;
        if(!s->fan_active)return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);
        s->fan_active=false;s->fan_result[0]=0U;
        present=read_synthetic_observation(&mask,&demand,&rpm,&temperature,&sequence,&acquired);
        valid=present&&mask==(uint8_t)OBS_PRESENT_REQUIRED_MASK&&demand<=100U&&rpm<=5000U&&temperature>=-400&&temperature<=1500;
        if(valid){s->fan_result[1]=(uint8_t)(rpm>>8);s->fan_result[2]=(uint8_t)rpm;s->fan_result[3]=(uint8_t)((uint16_t)temperature>>8);s->fan_result[4]=(uint8_t)temperature;s->fan_result[5]=0x81U;}
        else{s->fan_result[1]=0U;s->fan_result[2]=0U;s->fan_result[3]=0U;s->fan_result[4]=0U;s->fan_result[5]=0x80U;}
        (void)sequence;(void)acquired;
    } else if(control==3U){
        if(n!=4U)return response_negative(req[0],NRC_LENGTH,out,cap,out_n);
        if(!s->fan_available||s->fan_generation!=synthetic_generation){s->fan_available=false;return response_negative(req[0],NRC_SEQUENCE,out,cap,out_n);}
    } else return response_negative(req[0],NRC_SUBFUNCTION_UNSUPPORTED,out,cap,out_n);
    if (cap < 10U) return false;
    out[0]=0x71U;out[1]=control;out[2]=2U;out[3]=2U;
    (void)memcpy(&out[4],s->fan_result,6U);*out_n=10U;return true;
}

static void expire_extended_session(EjadServer *s,uint64_t now_ns)
{
    if(s==NULL||s->session!=3U||s->s3_deadline_ns==0U||now_ns<s->s3_deadline_ns)return;
    s->session=1U;s->unlocked=false;s->seed_pending=false;s->sum_active=false;
    s->sum_available=false;s->fan_active=false;s->fan_available=false;s->s3_deadline_ns=0U;
}

bool ejad_handle_uds(EjadServer *s, const uint8_t *req, size_t n,
                     uint64_t now_ns, uint8_t *out, size_t cap,
                     size_t *out_n, bool *suppress_positive)
{
    uint8_t sid;
    bool suppressed=false;
    if(s==NULL||req==NULL||out==NULL||out_n==NULL||suppress_positive==NULL||n==0U||n>EJAD_MAX_PDU)return false;
    sid=req[0];*out_n=0U;*suppress_positive=false;
    expire_extended_session(s,now_ns);
    if (s->session==3U && sid!=0x10U) s->s3_deadline_ns=now_ns+DEFAULT_S3_NS;
    if (sid != 0x10U && sid != 0x27U && sid != 0x22U && sid != 0x31U)
        return response_negative(sid,NRC_SERVICE_UNSUPPORTED,out,cap,out_n);
    if(!permission(s,sid)){
        uint8_t nrc=(sid==0x27U||sid==0x31U)?NRC_SERVICE_SESSION:NRC_SERVICE_SESSION;
        return response_negative(sid,nrc,out,cap,out_n);
    }
    switch(sid){
    case 0x10U:
        if(!session_service(s,req,n,out,cap,out_n,&suppressed,now_ns))return false;
        *suppress_positive=suppressed;return true;
    case 0x27U:
        if (!security_service(s,req,n,out,cap,out_n,now_ns)) return false;
        if (n >= 2U && (req[1]&0x80U)!=0U && *out_n>0U && out[0]==0x67U) { *out_n=0U;*suppress_positive=true; }
        return true;
    case 0x22U:return did_service(s,req,n,out,cap,out_n,now_ns);
    case 0x31U:
        if (!routine_service(s,req,n,out,cap,out_n)) return false;
        if (n >= 2U && (req[1]&0x80U)!=0U && *out_n>0U && out[0]==0x71U) { *out_n=0U;*suppress_positive=true; }
        return true;
    default:return response_negative(sid,NRC_SERVICE_UNSUPPORTED,out,cap,out_n);
    }
}

void ejad_server_init(EjadServer *s)
{
    if (s == NULL) return;
    (void)memset(s,0,sizeof(*s));
    s->session=1U;
    s->rx_resource_available=true;
    s->lockout_until_ns=monotonic_now_ns()+SECURITY_DELAY_NS;
}

static void reset_rx(EjadServer *s)
{
    s->rx_active=false;s->rx_length=0U;s->rx_used=0U;s->rx_next_sn=1U;s->rx_deadline_ns=0U;
    s->rx_wait_count=0U;s->rx_waiting_resource=false;
}

static void clear_frame(EjadCanFrame *f)
{
    f->can_id=EJAD_CAN_TX_ID;f->dlc=8U;(void)memset(f->data,0,sizeof(f->data));
}

static bool make_flow(EjadCanFrame *f,uint8_t status)
{
    clear_frame(f);f->data[0]=(uint8_t)(0x30U|status);f->data[1]=8U;f->data[2]=5U;return true;
}

/* All receiver CTS/WAIT issuance shares one resource decision and WFTmax path. */
static bool issue_rx_flow_control(EjadServer *s,EjadCanFrame *out,bool *has)
{
    if(s->rx_resource_available){
        s->rx_waiting_resource=false;
        s->rx_wait_count=0U;
        (void)make_flow(out,0U);
    }else{
        s->rx_waiting_resource=true;
        if(s->rx_wait_count>=3U){
            s->last_transport_result=EJAD_N_WFT_OVRN;
            reset_rx(s);
            *has=false;
            return true;
        }
        ++s->rx_wait_count;
        (void)make_flow(out,1U);
    }
    s->rx_fc_confirmation_pending=true;
    *has=true;
    return true;
}

static bool stmin_is_reserved(uint8_t b)
{
    return !(b<=0x7FU||(b>=0xF1U&&b<=0xF9U));
}

static uint64_t stmin_ns(uint8_t b)
{
    if(b<=0x7FU)return (uint64_t)b*UINT64_C(1000000);
    if(b>=0xF1U&&b<=0xF9U)return (uint64_t)(b-0xF0U)*UINT64_C(100000);
    return UINT64_C(127000000);
}

static bool start_tx(EjadServer *s,const uint8_t *p,size_t n,EjadCanFrame *f)
{
    size_t first;
    s->tx_stmin_reserved=false;
    if(n==0U)return false;
    if(n<=7U){clear_frame(f);f->data[0]=(uint8_t)n;(void)memcpy(&f->data[1],p,n);return true;}
    (void)memcpy(s->tx_data,p,n);s->tx_length=n;s->tx_sent=0U;s->tx_next_sn=1U;
    s->tx_active=true;s->tx_wait_fc=true;s->tx_wait_count=0U;s->tx_block_size=0U;s->tx_block_sent=0U;
    s->tx_bs_deadline_ns=UINT64_C(0);s->tx_cs_deadline_ns=UINT64_C(0);s->tx_due_ns=UINT64_C(0);s->tx_stmin_ns=TX_STMIN_NS;
    clear_frame(f);f->data[0]=(uint8_t)(0x10U|((n>>8)&0x0FU));f->data[1]=(uint8_t)n;
    first=(n<6U)?n:6U;(void)memcpy(&f->data[2],p,first);s->tx_sent=first;
    return true;
}

static bool dispatch_pdu(EjadServer *s,const uint8_t *p,size_t n,uint64_t now,EjadCanFrame *out,bool *has)
{
    uint8_t response[EJAD_MAX_PDU];size_t response_n=0U;bool suppressed=false;
    if(!ejad_handle_uds(s,p,n,now,response,sizeof(response),&response_n,&suppressed))return false;
    if(suppressed||response_n==0U){*has=false;return true;}
    *has=start_tx(s,response,response_n,out);
    if(s->tx_active&&*has)s->tx_wait_fc=true;
    return *has;
}

static bool valid_pad(const uint8_t *p,size_t from)
{
    size_t i;for(i=from;i<8U;++i)if(p[i]!=0U)return false;return true;
}

static bool expire_tx_timer(EjadServer *s,uint64_t now)
{
    if(s==NULL||!s->tx_active)return false;
    if(s->tx_wait_fc&&s->tx_bs_deadline_ns!=0U&&now>=s->tx_bs_deadline_ns){
        s->last_transport_result=EJAD_N_TIMEOUT_BS;
    } else if(!s->tx_wait_fc&&s->tx_cs_deadline_ns!=0U&&now>=s->tx_cs_deadline_ns){
        s->last_transport_result=EJAD_N_TIMEOUT_CS;
    } else return false;
    s->tx_active=false;s->tx_wait_fc=false;s->tx_bs_deadline_ns=0U;
    s->tx_cs_deadline_ns=0U;s->tx_stmin_reserved=false;return true;
}

bool ejad_server_receive(EjadServer *s,const EjadCanFrame *in,uint64_t now,
                         EjadCanFrame *out,bool *has)
{
    uint8_t type;size_t n,copy;
    if(s==NULL||in==NULL||out==NULL||has==NULL)return false;
    *has=false;
    if(in->can_id!=EJAD_CAN_RX_ID)return true;
    if(s->tx_confirmation_pending){if(now>=s->tx_confirmation_deadline_ns)ejad_server_tx_failed(s);return true;}
    if(s->rx_active&&s->rx_deadline_ns!=0U&&now>=s->rx_deadline_ns){s->last_transport_result=EJAD_N_TIMEOUT_CR;reset_rx(s);}
    (void)expire_tx_timer(s,now);
    if(in->dlc!=8U)return true;
    type=(uint8_t)(in->data[0]>>4);
    if (s->tx_active && type != 3U) return true;
    if(type==0U){
        n=(size_t)(in->data[0]&0x0FU);if(n<1U||n>7U||!valid_pad(in->data,n+1U))return true;
        if (s->rx_active) s->last_transport_result=EJAD_N_UNEXP_PDU;
        if(s->rx_active)reset_rx(s);
        return dispatch_pdu(s,&in->data[1],n,now,out,has);
    }
    if(type==1U){
        n=(size_t)(((size_t)(in->data[0]&0x0FU)<<8)|(size_t)in->data[1]);
        if(n==0U){
            n=(size_t)(((uint32_t)in->data[2]<<24)|((uint32_t)in->data[3]<<16)|((uint32_t)in->data[4]<<8)|(uint32_t)in->data[5]);
            if(n<=4095U)return true;
            s->last_transport_result=EJAD_N_BUFFER_OVFLW;
            (void)make_flow(out,2U);*has=true;return true;
        }
        if(n<8U)return true;
        if(n>EJAD_MAX_PDU){s->last_transport_result=EJAD_N_BUFFER_OVFLW;(void)make_flow(out,2U);*has=true;return true;}
        if (s->rx_active) s->last_transport_result=EJAD_N_UNEXP_PDU;
        if(s->rx_active)reset_rx(s);
        s->rx_length=n;s->rx_used=0U;s->rx_next_sn=1U;s->rx_block_count=0U;s->rx_active=true;s->rx_deadline_ns=0U;
        copy=n<6U?n:6U;(void)memcpy(s->rx_data,&in->data[2],copy);s->rx_used=copy;
        s->rx_wait_count=0U;s->rx_waiting_resource=false;
        return issue_rx_flow_control(s,out,has);
    }
    if(type==2U){
        if(!s->rx_active||s->rx_fc_confirmation_pending||s->rx_waiting_resource)return true;
        if((in->data[0]&0x0FU)!=s->rx_next_sn){s->last_transport_result=EJAD_N_WRONG_SN;reset_rx(s);return true;}
        s->rx_next_sn=(uint8_t)((s->rx_next_sn+1U)&0x0FU);
        copy=s->rx_length-s->rx_used;if(copy>7U)copy=7U;
        if(!valid_pad(in->data,copy+1U)){reset_rx(s);return true;}
        (void)memcpy(&s->rx_data[s->rx_used],&in->data[1],copy);s->rx_used+=copy;s->rx_deadline_ns=now+N_TIMEOUT_NS;
        if(s->rx_used==s->rx_length){n=s->rx_length;reset_rx(s);return dispatch_pdu(s,s->rx_data,n,now,out,has);}
        ++s->rx_block_count;
        if (s->rx_block_count == 8U) {
            s->rx_block_count=0U;
            s->rx_deadline_ns=0U;
            return issue_rx_flow_control(s,out,has);
        }
        return true;
    }
    if(type==3U){
        uint8_t fs=(uint8_t)(in->data[0]&0x0FU);
        if(!s->tx_active||!s->tx_wait_fc)return true;
        if (!valid_pad(in->data,3U)) {s->last_transport_result=EJAD_N_INVALID_FS;s->tx_active=false;s->tx_stmin_reserved=false;return true;}
        if(fs==1U){
            s->tx_bs_deadline_ns=now+N_TIMEOUT_NS;s->tx_cs_deadline_ns=0U;return true;
        }
        if(fs==2U){s->last_transport_result=EJAD_N_BUFFER_OVFLW;s->tx_active=false;s->tx_stmin_reserved=false;return true;}
        if(fs!=0U){s->last_transport_result=EJAD_N_INVALID_FS;s->tx_active=false;s->tx_stmin_reserved=false;return true;}
        s->tx_wait_count=0U;s->tx_block_size=in->data[1];s->tx_block_sent=0U;
        if(stmin_is_reserved(in->data[2]))s->tx_stmin_reserved=true;
        s->tx_stmin_ns=s->tx_stmin_reserved?UINT64_C(127000000):stmin_ns(in->data[2]);
        s->tx_wait_fc=false;s->tx_due_ns=now+s->tx_stmin_ns;
        /* CTS ends the N_Bs wait and starts a fresh N_Cs interval for this block. */
        s->tx_bs_deadline_ns=0U;s->tx_cs_deadline_ns=now+N_TIMEOUT_NS;return ejad_server_poll(s,now,out,has);
    }
    return true;
}


static void apply_session_transition(EjadServer *s,uint64_t confirmation_ns)
{
    uint8_t target;
    if (s==NULL || !s->session_transition_pending) return;
    { uint8_t old=s->session;
      target=s->pending_session;s->session_transition_pending=false;s->session=target;
      s->unlocked=false;s->seed_pending=false;s->sum_active=false;s->fan_active=false;
      if (old!=target) s->fan_available=false;
      if (old==3U && target!=3U) s->sum_available=false;
    }
    s->s3_deadline_ns=(target==3U)?confirmation_ns+DEFAULT_S3_NS:0U;
    if(target==1U){s->sum_active=false;s->sum_available=false;s->fan_active=false;s->fan_available=false;}
}

void ejad_server_set_rx_resource_available(EjadServer *s,bool available)
{
    if(s!=NULL)s->rx_resource_available=available;
}

void ejad_server_tx_submitted(EjadServer *s,uint64_t request_ns)
{
    if (s==NULL) return;
    s->tx_confirmation_pending=true;
    s->tx_confirmation_deadline_ns=request_ns+N_TIMEOUT_NS;
}

void ejad_server_tx_confirm(EjadServer *s,uint64_t confirmation_ns)
{
    if (s==NULL||!s->tx_confirmation_pending) return;
    if (confirmation_ns>=s->tx_confirmation_deadline_ns) {ejad_server_tx_failed(s);return;}
    s->tx_confirmation_pending=false;s->tx_confirmation_deadline_ns=0U;
    if (s->rx_fc_confirmation_pending) {
        s->rx_fc_confirmation_pending=false;
        if (s->rx_active && !s->rx_waiting_resource) s->rx_deadline_ns=confirmation_ns+N_TIMEOUT_NS;
    }
    if (s->tx_active) {
        if (s->tx_wait_fc) {
            s->tx_bs_deadline_ns=confirmation_ns+N_TIMEOUT_NS;s->tx_cs_deadline_ns=0U;
        } else if (s->tx_sent<s->tx_length) {
            s->tx_due_ns=confirmation_ns+s->tx_stmin_ns;
            s->tx_bs_deadline_ns=0U;s->tx_cs_deadline_ns=confirmation_ns+N_TIMEOUT_NS;
        }
    }
    if (!s->tx_active || s->tx_sent>=s->tx_length) {
        if(s->tx_sent>=s->tx_length){s->tx_stmin_reserved=false;s->tx_bs_deadline_ns=0U;s->tx_cs_deadline_ns=0U;}
        apply_session_transition(s,confirmation_ns);
    }
}

void ejad_server_tx_failed(EjadServer *s)
{
    if (s==NULL) return;
    s->session_transition_pending=false;s->last_transport_result=EJAD_N_TIMEOUT_A;
    s->tx_active=false;s->tx_wait_fc=false;s->tx_stmin_reserved=false;s->tx_confirmation_pending=false;
    s->tx_confirmation_deadline_ns=0U;s->tx_bs_deadline_ns=0U;s->tx_cs_deadline_ns=0U;s->rx_fc_confirmation_pending=false;reset_rx(s);
}

bool ejad_server_poll(EjadServer *s,uint64_t now,EjadCanFrame *out,bool *has)
{
    size_t count;
    if (s == NULL || out == NULL || has == NULL) return false;
    *has=false;
    expire_extended_session(s,now);
    if(s->tx_confirmation_pending){if(now>=s->tx_confirmation_deadline_ns)ejad_server_tx_failed(s);return true;}
    if(s->rx_active&&s->rx_deadline_ns!=0U&&now>=s->rx_deadline_ns){s->last_transport_result=EJAD_N_TIMEOUT_CR;reset_rx(s);}
    if(s->rx_active&&s->rx_waiting_resource&&!s->rx_fc_confirmation_pending)
        return issue_rx_flow_control(s,out,has);
    if(expire_tx_timer(s,now))return true;
    if(!s->tx_active||s->tx_wait_fc||now<s->tx_due_ns)return true;
    clear_frame(out);out->data[0]=(uint8_t)(0x20U|s->tx_next_sn);s->tx_next_sn=(uint8_t)((s->tx_next_sn+1U)&0x0FU);
    count=s->tx_length-s->tx_sent;if(count>7U)count=7U;(void)memcpy(&out->data[1],&s->tx_data[s->tx_sent],count);s->tx_sent+=count;s->tx_block_sent++;*has=true;
    if(s->tx_sent>=s->tx_length){s->tx_active=false;s->tx_wait_fc=false;return true;}
    if(s->tx_block_size!=0U&&s->tx_block_sent>=s->tx_block_size){s->tx_wait_fc=true;s->tx_bs_deadline_ns=now+N_TIMEOUT_NS;s->tx_cs_deadline_ns=0U;}
    else s->tx_due_ns=now+s->tx_stmin_ns;
    return true;
}

static uint64_t monotonic_now_ns(void)
{
    struct timespec ts;if(clock_gettime(CLOCK_MONOTONIC,&ts)!=0)return 0U;
    return (uint64_t)ts.tv_sec*UINT64_C(1000000000)+(uint64_t)ts.tv_nsec;
}

static bool frame_matches(const struct can_frame *raw,const struct can_frame *expected)
{
    return raw->can_id==expected->can_id&&raw->can_dlc==expected->can_dlc&&
           memcmp(raw->data,expected->data,8U)==0;
}

static bool submit_raw_frame(int fd,EjadServer *server,const EjadCanFrame *frame,
                             struct can_frame *pending,bool *pending_confirm)
{
    struct can_frame raw;uint64_t request_ns;
    (void)memset(&raw,0,sizeof(raw));raw.can_id=frame->can_id;raw.can_dlc=frame->dlc;
    (void)memcpy(raw.data,frame->data,8U);request_ns=monotonic_now_ns();
    if(write(fd,&raw,sizeof(raw))!=(ssize_t)sizeof(raw)){
        ejad_server_tx_failed(server);return false;
    }
    *pending=raw;*pending_confirm=true;ejad_server_tx_submitted(server,request_ns);return true;
}

int ejad_server_run(const char *ifname)
{
    int fd,own_msgs=1;struct ifreq ifr;struct sockaddr_can addr;struct can_filter filters[2];
    EjadServer server;struct can_frame pending_tx;bool pending_confirm=false;
    if(ifname==NULL)return -1;
    fd=socket(PF_CAN,SOCK_RAW,CAN_RAW);if(fd<0)return -1;
    (void)memset(&ifr,0,sizeof(ifr));(void)strncpy(ifr.ifr_name,ifname,IFNAMSIZ-1U);
    if(ioctl(fd,SIOCGIFINDEX,&ifr)<0){(void)close(fd);return -1;}
    filters[0].can_id=EJAD_CAN_RX_ID;filters[1].can_id=EJAD_CAN_TX_ID;
    filters[0].can_mask=CAN_SFF_MASK|CAN_EFF_FLAG|CAN_RTR_FLAG;
    filters[1].can_mask=CAN_SFF_MASK|CAN_EFF_FLAG|CAN_RTR_FLAG;
    if(setsockopt(fd,SOL_CAN_RAW,CAN_RAW_FILTER,filters,sizeof(filters))<0||
       setsockopt(fd,SOL_CAN_RAW,CAN_RAW_RECV_OWN_MSGS,&own_msgs,sizeof(own_msgs))<0){
        (void)close(fd);return -1;
    }
    (void)memset(&addr,0,sizeof(addr));addr.can_family=AF_CAN;addr.can_ifindex=ifr.ifr_ifindex;
    if(bind(fd,(struct sockaddr *)&addr,sizeof(addr))<0){(void)close(fd);return -1;}
    ejad_server_init(&server);
    for(;;){
        fd_set readfds;struct timeval tv;int rc;struct can_frame raw;struct iovec iov;
        struct msghdr msg;EjadCanFrame in,out;bool has=false;uint64_t now;
        FD_ZERO(&readfds);FD_SET(fd,&readfds);tv.tv_sec=0;tv.tv_usec=10000;
        rc=select(fd+1,&readfds,NULL,NULL,&tv);if(rc<0){if(errno==EINTR)continue;(void)close(fd);return -1;}
        now=monotonic_now_ns();
        if(rc>0&&FD_ISSET(fd,&readfds)){
            (void)memset(&raw,0,sizeof(raw));(void)memset(&msg,0,sizeof(msg));
            iov.iov_base=&raw;iov.iov_len=sizeof(raw);msg.msg_iov=&iov;msg.msg_iovlen=1U;
            if(recvmsg(fd,&msg,0)!=(ssize_t)sizeof(raw)){ejad_server_tx_failed(&server);continue;}
            now=monotonic_now_ns();
            if((msg.msg_flags&MSG_CONFIRM)!=0){
                if(pending_confirm&&frame_matches(&raw,&pending_tx)){
                    pending_confirm=false;ejad_server_tx_confirm(&server,now);
                }
                continue;
            }
            /* Preserve all CAN identifier flags so only a standard 11-bit data frame matches. */
            in.can_id=raw.can_id;in.dlc=raw.can_dlc;(void)memcpy(in.data,raw.data,8U);
            if(!ejad_server_receive(&server,&in,now,&out,&has))continue;
            if(has)(void)submit_raw_frame(fd,&server,&out,&pending_tx,&pending_confirm);
        }
        has=false;
        if(ejad_server_poll(&server,now,&out,&has)&&has)
            (void)submit_raw_frame(fd,&server,&out,&pending_tx,&pending_confirm);
        if(pending_confirm&&!server.tx_confirmation_pending)pending_confirm=false;
    }
}
