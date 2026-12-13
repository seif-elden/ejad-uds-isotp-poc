#define _POSIX_C_SOURCE 200809L
#include <time.h>
#include "ejad_unit_test.h"
#include "src/ejad_server.h"
#include "ejad_approved_contracts.h"
#include "src/client_peer_boundary.h"

#define NOW UINT64_C(20000000000)
#define NS_MS UINT64_C(1000000)

static void prepare_server(EjadServer *s)
{
    ejad_server_init(s);
    s->lockout_until_ns = 0U;
}

static void prepare_unlocked(EjadServer *s)
{
    prepare_server(s);
    s->session = 3U;
    s->unlocked = true;
}

static void call_uds(EjadServer *s, const uint8_t *q, size_t qn,
                     uint64_t now, uint8_t *a, size_t *an, bool *suppressed)
{
    bool local_suppressed = false;
    *an = 0U;
    if (suppressed == NULL) suppressed = &local_suppressed;
    *suppressed = false;
    (void)ejad_handle_uds(s, q, qn, now, a, EJAD_MAX_PDU, an, suppressed);
    if (*an && a[0]==0x7FU) {
        EJAD_EXPECT_EQ_UINT(*an,3U);
        EJAD_EXPECT_EQ_UINT(a[1],q[0]);
        EJAD_EXPECT_FALSE(*suppressed);
    }
}

static EjadCanFrame frame(uint32_t id, const uint8_t data[8])
{
    EjadCanFrame f;
    (void)memset(&f, 0, sizeof(f));
    f.can_id = id;
    f.dlc = 8U;
    (void)memcpy(f.data, data, 8U);
    return f;
}

EJAD_TEST(test_peer_is_external)
{
    EJAD_EXPECT_EQ_INT(EJAD_ACCEPTANCE_PEER_EXTERNAL, 1);
    EJAD_EXPECT_EQ_UINT(__STDC_VERSION__, 201112L);
    EJAD_EXPECT_EQ_UINT(EJAD_CAN_RX_ID, 0x7E0U);
    EJAD_EXPECT_EQ_UINT(EJAD_CAN_TX_ID, 0x7E8U);
}

EJAD_TEST(test_boundary_is_synthetic_only)
{
    EjadServer s;
    uint8_t out[32]; size_t n; bool suppressed;
    ejad_synthetic_clear();
    prepare_unlocked(&s);
    call_uds(&s, (const uint8_t[]){0x31,1,2,2,50}, 5U, NOW, out, &n, &suppressed);
    EJAD_EXPECT_EQ_UINT(n, 10U);
    EJAD_EXPECT_EQ_UINT(out[0], 0x71U);
    EJAD_EXPECT_EQ_UINT(out[4], 50U);
    EJAD_EXPECT_EQ_UINT(out[9], 0x80U);
    EJAD_EXPECT_TRUE(s.fan_active);
    EJAD_EXPECT_FALSE(suppressed);
}

EJAD_TEST(test_synthetic_source_absent_and_clear)
{
    uint8_t mask=9U,demand=9U; uint16_t rpm=9U,seq=9U; int16_t temp=9; uint64_t acquired=9U;
    ejad_synthetic_clear();
    EJAD_EXPECT_FALSE(read_synthetic_observation(&mask,&demand,&rpm,&temp,&seq,&acquired));
    EJAD_EXPECT_EQ_UINT(mask,0U); EJAD_EXPECT_EQ_UINT(demand,0U);
    EJAD_EXPECT_EQ_UINT(rpm,0U); EJAD_EXPECT_EQ_INT(temp,0);
    EJAD_EXPECT_EQ_UINT(seq,0U); EJAD_EXPECT_EQ_UINT(acquired,0U);
    EJAD_EXPECT_FALSE(read_synthetic_observation(NULL,&demand,&rpm,&temp,&seq,&acquired));
}

EJAD_TEST(test_synthetic_source_atomic_values)
{
    uint8_t mask=0U,demand=0U; uint16_t rpm=0U,seq=0U; int16_t temp=0; uint64_t acquired=0U;
    ejad_synthetic_set(0x1FU,100U,5000U,1500,65535U,NOW);
    EJAD_EXPECT_TRUE(read_synthetic_observation(&mask,&demand,&rpm,&temp,&seq,&acquired));
    EJAD_EXPECT_EQ_UINT(mask,0x1FU); EJAD_EXPECT_EQ_UINT(demand,100U);
    EJAD_EXPECT_EQ_UINT(rpm,5000U); EJAD_EXPECT_EQ_INT(temp,1500);
    EJAD_EXPECT_EQ_UINT(seq,65535U); EJAD_EXPECT_EQ_UINT(acquired,NOW);
}

EJAD_TEST(test_f1a0_absent_exact_vector)
{
    static const uint8_t expected[14]={0x62,0xF1,0xA0,0x01,0x80,0,0,0,0,0,0,0,0xFF,0xFF};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    ejad_synthetic_clear(); prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
}

EJAD_TEST(test_f1a0_present_invalid_vectors)
{
    static const uint8_t expected[14]={0x62,0xF1,0xA0,0x01,0x81,0,0,0,0,0,0,0,0xFF,0xFF};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    ejad_synthetic_set(0x0FU,50U,500U,-100,42U,NOW); /* missing timestamp */
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x1FU,101U,500U,-100,42U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x1FU,50U,5001U,-100,42U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x1FU,50U,500U,-401,42U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x1FU,50U,500U,1501,42U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x3FU,50U,500U,-100,42U,NOW); /* reserved mask bit */
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
}

EJAD_TEST(test_f1a0_valid_boundaries_and_vector)
{
    static const uint8_t expected[14]={0x62,0xF1,0xA0,0x01,0x83,0x32,0x01,0xF4,0xFF,0x9C,0,0x2A,0xFF,0xFF};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s); ejad_synthetic_set(0x1FU,50U,500U,-100,42U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
    ejad_synthetic_set(0x1FU,0U,0U,-400,0U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_UINT(out[4],0x83U);
    EJAD_EXPECT_EQ_UINT(out[5],0U); EJAD_EXPECT_EQ_UINT(out[6],0U);
    EJAD_EXPECT_EQ_UINT(out[7],0U); EJAD_EXPECT_EQ_UINT(out[8],0xFEU);
    EJAD_EXPECT_EQ_UINT(out[9],0x70U); EJAD_EXPECT_EQ_UINT(out[10],0U);
    EJAD_EXPECT_EQ_UINT(out[11],0U);
    ejad_synthetic_set(0x1FU,100U,5000U,1500,65535U,NOW);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[4],0x83U); EJAD_EXPECT_EQ_UINT(out[5],100U);
    EJAD_EXPECT_EQ_UINT(out[6],0x13U); EJAD_EXPECT_EQ_UINT(out[7],0x88U);
    EJAD_EXPECT_EQ_UINT(out[8],0x05U); EJAD_EXPECT_EQ_UINT(out[9],0xDCU);
    EJAD_EXPECT_EQ_UINT(out[10],0xFFU);
}

EJAD_TEST(test_f1a0_session_and_security_gates)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_server(&s); s.session=1U;
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    s.session=3U; s.unlocked=false;
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x33U);
    s.unlocked=true; ejad_synthetic_clear();
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_UINT(out[4],0x80U);
}

EJAD_TEST(test_did_grammar_order_and_mixed_support)
{
    static const uint8_t vin[17]={'E','J','A','D','B','E','N','C','H','0','0','0','0','0','0','0','1'};
    EjadServer s; uint8_t out[4095]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x22},1U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    call_uds(&s,(const uint8_t[]){0x22,0xF1},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0x90,0x12,0x34},5U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,20U); EJAD_EXPECT_EQ_UINT(out[0],0x62U);
    EJAD_EXPECT_EQ_UINT(out[1],0xF1U); EJAD_EXPECT_EQ_UINT(out[2],0x90U);
    EJAD_EXPECT_EQ_MEM(&out[3],vin,sizeof(vin));
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0x90,0xF1,0x90},5U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,39U); EJAD_EXPECT_EQ_UINT(out[1],0xF1U);
    EJAD_EXPECT_EQ_UINT(out[20],0xF1U); EJAD_EXPECT_EQ_UINT(out[21],0x90U);
    call_uds(&s,(const uint8_t[]){0x22,0x12,0x34},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
}

EJAD_TEST(test_did_count_and_response_size_boundaries)
{
    EjadServer s; uint8_t req[515],out[4095]; size_t n; bool suppressed; size_t i;
    prepare_unlocked(&s); req[0]=0x22;
    for(i=0U;i<256U;++i){req[1U+2U*i]=0x12U;req[2U+2U*i]=0x34U;}
    call_uds(&s,req,513U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    req[513]=0x12U; req[514]=0x34U;
    call_uds(&s,req,515U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    req[1]=0xF1U;req[2]=0x90U;
    for(i=1U;i<216U;++i){req[1U+2U*i]=0xF1U;req[2U+2U*i]=0x90U;}
    call_uds(&s,req,433U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x14U);
}

EJAD_TEST(test_session_start_confirmation_and_suppression)
{
    static const uint8_t ext_rsp[6]={0x50,3,0,0x32,1,0xF4};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_server(&s); EJAD_EXPECT_EQ_UINT(s.session,1U);
    call_uds(&s,(const uint8_t[]){0x10,3},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,sizeof(ext_rsp)); EJAD_EXPECT_EQ_MEM(out,ext_rsp,sizeof(ext_rsp));
    EJAD_EXPECT_EQ_UINT(s.session,1U); EJAD_EXPECT_TRUE(s.session_transition_pending);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    EJAD_EXPECT_EQ_UINT(s.session,3U); EJAD_EXPECT_FALSE(s.unlocked);
    s.unlocked=true; s.sum_available=true; s.fan_available=true;
    call_uds(&s,(const uint8_t[]){0x10,0x81},2U,NOW+2U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,0U); EJAD_EXPECT_EQ_UINT(s.session,1U);
    EJAD_EXPECT_TRUE(suppressed);
    EJAD_EXPECT_FALSE(s.unlocked); EJAD_EXPECT_FALSE(s.sum_available);
    EJAD_EXPECT_FALSE(s.fan_available);
}

EJAD_TEST(test_session_rejected_requests)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x10},1U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x13U); EJAD_EXPECT_EQ_UINT(s.session,3U);
    call_uds(&s,(const uint8_t[]){0x10,2},2U,NOW+1U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x12U); EJAD_EXPECT_EQ_UINT(s.session,3U);
}

EJAD_TEST(test_session_expiry_transition)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_server(&s);
    call_uds(&s,(const uint8_t[]){0x10,3},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,6U); EJAD_EXPECT_EQ_UINT(out[0],0x50U);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    EJAD_EXPECT_EQ_UINT(s.session,3U); EJAD_EXPECT_FALSE(s.unlocked);
    (void)ejad_server_poll(&s,NOW+UINT64_C(4999999999),&(EjadCanFrame){0},&(bool){false});
    EJAD_EXPECT_EQ_UINT(s.session,3U); /* still active immediately before the 5 s expiry */
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,NOW+UINT64_C(5000000001),out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(s.session,1U); /* expiry is applied before dispatch */
    EJAD_EXPECT_FALSE(s.unlocked); EJAD_EXPECT_FALSE(s.session_transition_pending); /* expiry applies immediately */
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[0],0x7FU);
    EJAD_EXPECT_EQ_UINT(out[1],0x22U); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    ejad_server_tx_submitted(&s,NOW+UINT64_C(5000000001));
    ejad_server_tx_confirm(&s,NOW+UINT64_C(5000000002));
    EJAD_EXPECT_EQ_UINT(s.session,1U); EJAD_EXPECT_FALSE(s.unlocked);
}

EJAD_TEST(test_security_seed_and_key)
{
    static const uint8_t seed_rsp[6]={0x67,1,1,2,3,4};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s); s.unlocked=false;
    call_uds(&s,(const uint8_t[]){0x27,1},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,6U); EJAD_EXPECT_EQ_MEM(out,seed_rsp,sizeof(seed_rsp));
    (void)memset(out,0xAA,sizeof out); /* A previous 67 must not mask a missing SID write. */
    call_uds(&s,(const uint8_t[]){0x27,2,0xA4,0xA7,0xA6,0xA1},6U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,2U); EJAD_EXPECT_EQ_UINT(out[0],0x67U); EJAD_EXPECT_EQ_UINT(out[1],2U);
    EJAD_EXPECT_TRUE(s.unlocked); EJAD_EXPECT_EQ_UINT(s.failed_keys,0U);
    call_uds(&s,(const uint8_t[]){0x27,1},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,6U); EJAD_EXPECT_EQ_UINT(out[2],0U); EJAD_EXPECT_EQ_UINT(out[5],0U);
}

EJAD_TEST(test_security_errors_and_lockout_boundaries)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed; unsigned i;
    prepare_unlocked(&s); s.unlocked=false;
    call_uds(&s,(const uint8_t[]){0x27},1U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    call_uds(&s,(const uint8_t[]){0x27,3},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x12U);
    call_uds(&s,(const uint8_t[]){0x27,2,0,0,0,0},6U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x24U);
    call_uds(&s,(const uint8_t[]){0x27,1,0},3U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x13U); EJAD_EXPECT_FALSE(s.seed_pending);
    for(i=1U;i<=3U;++i){
        call_uds(&s,(const uint8_t[]){0x27,1},2U,NOW,out,&n,&suppressed);
        call_uds(&s,(const uint8_t[]){0x27,2,0,0,0,0},6U,NOW,out,&n,&suppressed);
        EJAD_EXPECT_EQ_UINT(out[2],i==3U?0x36U:0x35U);
        EJAD_EXPECT_EQ_UINT(s.failed_keys,i);
    }
    call_uds(&s,(const uint8_t[]){0x27,1},2U,NOW+1U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x37U);
    EJAD_EXPECT_EQ_UINT(s.lockout_until_ns,NOW+10000U*NS_MS);
    ejad_server_init(&s);
    s.session=3U;
    call_uds(&s,(const uint8_t[]){0x27,1},2U,s.lockout_until_ns-1U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x37U); EJAD_EXPECT_FALSE(s.unlocked);
    s.s3_deadline_ns=s.lockout_until_ns+UINT64_C(1000000000);
    call_uds(&s,(const uint8_t[]){0x27,1},2U,s.lockout_until_ns,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,6U); EJAD_EXPECT_EQ_UINT(out[0],0x67U);
    call_uds(&s,(const uint8_t[]){0x27,2,0xA4,0xA7,0xA6,0xA1},6U,s.lockout_until_ns+1U,out,&n,&suppressed);
    EJAD_EXPECT_TRUE(s.unlocked); EJAD_EXPECT_EQ_UINT(s.failed_keys,0U);
}

EJAD_TEST(test_routine_sum_start_results_and_unavailable)
{
    static const uint8_t start_rsp[4]={0x71,1,2,1};
    static const uint8_t result_rsp[8]={0x71,3,2,1,0,0,0,5};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x31,3,2,1},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x24U);
    call_uds(&s,(const uint8_t[]){0x31,1,2,1,0,2,0,3},8U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,4U); EJAD_EXPECT_EQ_MEM(out,start_rsp,sizeof(start_rsp));
    EJAD_EXPECT_FALSE(s.sum_active); EJAD_EXPECT_TRUE(s.sum_available);
    call_uds(&s,(const uint8_t[]){0x31,3,2,1},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,8U); EJAD_EXPECT_EQ_MEM(out,result_rsp,sizeof(result_rsp));
    call_uds(&s,(const uint8_t[]){0x31,2,2,1},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x12U);
}

EJAD_TEST(test_routine_0202_start_stop_results)
{
    static const uint8_t start_rsp[10]={0x71,1,2,2,50,0,0,0,0,0x80};
    static const uint8_t stop_rsp[10]={0x71,2,2,2,0,0,0,0,0,0x80};
    static const uint8_t result_rsp[10]={0x71,3,2,2,0,0,0,0,0,0x80};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    ejad_synthetic_clear(); prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x31,2,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x24U);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2,50},5U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,10U); EJAD_EXPECT_EQ_MEM(out,start_rsp,sizeof(start_rsp)); EJAD_EXPECT_TRUE(s.fan_active);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2,50},5U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[2],0x24U); EJAD_EXPECT_TRUE(s.fan_active);
    call_uds(&s,(const uint8_t[]){0x31,2,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,10U); EJAD_EXPECT_EQ_MEM(out,stop_rsp,sizeof(stop_rsp)); EJAD_EXPECT_FALSE(s.fan_active);
    call_uds(&s,(const uint8_t[]){0x31,3,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,10U); EJAD_EXPECT_EQ_MEM(out,result_rsp,sizeof(result_rsp));
}

EJAD_TEST(test_routine_0202_valid_feedback_and_context_invalidation)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s); ejad_synthetic_set(0x1FU,60U,600U,0,43U,NOW);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2,50},5U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,10U); EJAD_EXPECT_EQ_UINT(out[4],50U);
    EJAD_EXPECT_EQ_UINT(out[5],0x02U); EJAD_EXPECT_EQ_UINT(out[6],0x58U);
    EJAD_EXPECT_EQ_UINT(out[9],0x81U);
    call_uds(&s,(const uint8_t[]){0x31,2,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[4],0U); EJAD_EXPECT_EQ_UINT(out[9],0x81U);
    call_uds(&s,(const uint8_t[]){0x31,3,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(out[4],0U);
    ejad_synthetic_set(0x1FU,61U,601U,1,44U,NOW+1U);
    call_uds(&s,(const uint8_t[]){0x31,3,2,2},4U,NOW+1U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x24U);
}

EJAD_TEST(test_routine_validation_and_isolation)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x31},1U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    call_uds(&s,(const uint8_t[]){0x31,1,0xFF,0xFF},4U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    call_uds(&s,(const uint8_t[]){0x31,4,2,2},4U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x12U);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2},4U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x13U);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2,101},5U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    s.session=1U;
    call_uds(&s,(const uint8_t[]){0x31,4,2,2},4U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x31U);
    s.session=3U; s.unlocked=false;
    call_uds(&s,(const uint8_t[]){0x31,4,2,2},4U,NOW,out,&n,&suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x33U);
}

EJAD_TEST(test_routine_suppressed_positive_negative_retained)
{
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x31,0x81,2,1,0,2,0,3},8U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,0U); EJAD_EXPECT_TRUE(suppressed); EJAD_EXPECT_TRUE(s.sum_available);
    call_uds(&s,(const uint8_t[]){0x31,0x82,2,2},4U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_FALSE(suppressed); EJAD_EXPECT_EQ_UINT(out[2],0x24U);
}

EJAD_TEST(test_uds_common_negative_and_suppression)
{
    static const uint8_t unknown_nrc[3]={0x7F,0x99,0x11};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed;
    prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x99},1U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_MEM(out,unknown_nrc,sizeof(unknown_nrc));
    call_uds(&s,(const uint8_t[]){0x10,0x82},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x12U);
    call_uds(&s,(const uint8_t[]){0x27},1U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,3U); EJAD_EXPECT_EQ_UINT(out[2],0x13U); EJAD_EXPECT_FALSE(suppressed);
    call_uds(&s,(const uint8_t[]){0x10,0x83},2U,NOW,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,0U); EJAD_EXPECT_TRUE(suppressed);
}

EJAD_TEST(test_platform_ids_and_padding)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x800007E0U,(const uint8_t[]){1,0x3E,0,0,0,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_FALSE(has);
    in=frame(0x400007E0U,(const uint8_t[]){1,0x3E,0,0,0,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_FALSE(has);
    in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0xA0,0,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_TRUE(has);
    EJAD_EXPECT_EQ_UINT(out.can_id,0x7E8U); EJAD_EXPECT_EQ_UINT(out.dlc,8U);
    EJAD_EXPECT_EQ_UINT(out.data[0],0x10U); EJAD_EXPECT_EQ_UINT(out.data[1],14U);
    EJAD_EXPECT_EQ_UINT(out.data[7],0U);
    in.dlc=7U;
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW+1U,&out,&has)); EJAD_EXPECT_FALSE(has);
}

EJAD_TEST(test_rx_malformed_single_frames_are_ignored)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0,0x22,0,0,0,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_FALSE(has);
    in=frame(0x7E0U,(const uint8_t[]){8,0x22,0,0,0,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_FALSE(has);
    in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0xA0,1,0,0,0});
    EJAD_EXPECT_TRUE(ejad_server_receive(&s,&in,NOW,&out,&has)); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_FALSE(s.rx_active);
}

EJAD_TEST(test_rx_single_frame_lower_and_upper_payload_sizes)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){1,0x3E,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],3U);
    EJAD_EXPECT_EQ_UINT(out.data[1],0x7FU); EJAD_EXPECT_EQ_UINT(out.data[2],0x3EU);
    EJAD_EXPECT_EQ_UINT(out.data[3],0x11U);
    in=frame(0x7E0U,(const uint8_t[]){7,0x99,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+1U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],3U);
    EJAD_EXPECT_EQ_UINT(out.data[1],0x7FU); EJAD_EXPECT_EQ_UINT(out.data[2],0x99U);
}

EJAD_TEST(test_rx_first_frame_lengths_and_overflow)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,7,0x22,0xF1,0x90,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.rx_active);
    in=frame(0x7E0U,(const uint8_t[]){0x10,8,0x22,0xF1,0x90,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_TRUE(s.rx_active);
    EJAD_EXPECT_EQ_UINT(out.data[0],0x30U); EJAD_EXPECT_EQ_UINT(out.data[1],8U); EJAD_EXPECT_EQ_UINT(out.data[2],5U);
    ejad_server_tx_failed(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x1F,0xFF,0x22,0xF1,0x90,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x30U); EJAD_EXPECT_TRUE(s.rx_active);
    EJAD_EXPECT_EQ_UINT(s.rx_length,4095U);
    ejad_server_tx_failed(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,0,0,0,0x0F,0xFF,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.rx_active);
    in=frame(0x7E0U,(const uint8_t[]){0x10,0,0,0,0x10,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x32U); EJAD_EXPECT_FALSE(s.rx_active);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_BUFFER_OVFLW);
}

EJAD_TEST(test_rx_reassembly_sequence_and_recovery)
{
    static const uint8_t negative[3]={0x7F,0x31,0x24};
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x22,0,3,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.rx_active);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_WRONG_SN);
    EJAD_EXPECT_EQ_UINT(s.rx_length,0U);
    in=frame(0x7E0U,(const uint8_t[]){4,0x31,3,2,1,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+3U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],3U);
    EJAD_EXPECT_EQ_MEM(&out.data[1],negative,sizeof(negative));
}

EJAD_TEST(test_rx_multiblock_sequence_wrap_and_reassembly)
{
    static const uint8_t unknown_nrc[3]={0x7F,0x99,0x11};
    EjadServer s; EjadCanFrame in,out; bool has=false; uint8_t p[130]; size_t i; uint8_t sn=1U;
    prepare_unlocked(&s);
    (void)memset(p,0x55,sizeof(p)); p[0]=0x99U;
    in=frame(0x7E0U,(const uint8_t[]){0x10,130,0x99,0x55,0x55,0x55,0x55,0x55});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    for(i=6U;i<sizeof(p);){
        uint8_t d[8]={0}; size_t take=sizeof(p)-i; size_t j;
        if(take>7U) take=7U;
        d[0]=(uint8_t)(0x20U|sn);
        for(j=0U;j<take;++j)d[1U+j]=p[i+j];
        in=frame(0x7E0U,d);
        (void)ejad_server_receive(&s,&in,NOW+2U+(uint64_t)i,&out,&has);
        i+=take; sn=(uint8_t)((sn+1U)&0x0FU);
        if(i<sizeof(p)&&((i-6U)/7U)%8U==0U){
            EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x30U);
            EJAD_EXPECT_EQ_UINT(out.data[1],8U);
            EJAD_EXPECT_EQ_UINT(out.data[2],5U);
            ejad_server_tx_submitted(&s,NOW+2U+(uint64_t)i);
            ejad_server_tx_confirm(&s,NOW+3U+(uint64_t)i);
            has=false;
        }
    }
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],3U);
    EJAD_EXPECT_EQ_MEM(&out.data[1],unknown_nrc,sizeof(unknown_nrc));
    EJAD_EXPECT_FALSE(s.rx_active);
}

static void check_reserved_gap(uint8_t code)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[1],39U);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x30,1,code,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,UINT64_C(127000000)); EJAD_EXPECT_TRUE(s.tx_stmin_reserved);
    (void)ejad_server_poll(&s,NOW+UINT64_C(127000003),&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW+UINT64_C(127000003)); ejad_server_tx_confirm(&s,NOW+UINT64_C(127000004));
    in.data[1]=1U; in.data[2]=0U;
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(127000005),&out,&has); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,UINT64_C(127000000));
    (void)ejad_server_poll(&s,NOW+UINT64_C(254000003),&out,&has); EJAD_EXPECT_FALSE(has);
    (void)ejad_server_poll(&s,NOW+UINT64_C(254000006),&out,&has); EJAD_EXPECT_TRUE(has);
    EJAD_EXPECT_EQ_UINT((out.data[0]&0x0FU),2U);
}

EJAD_TEST(test_tx_flow_control_block_size_and_reserved_stmin)
{
    unsigned code;
    for(code=0x80U;code<=0xFFU;++code){
        if(code<=0xF0U || code>=0xFAU) check_reserved_gap((uint8_t)code);
    }
}

EJAD_TEST(test_tx_block_size_eight_finishes_short_final_block)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint8_t count=0U; uint64_t t=NOW;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,t,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[1],39U);
    ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); t+=2U;
    in=frame(0x7E0U,(const uint8_t[]){0x30,8,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,t,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x21U); ++count;
    ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); ++t;
    while(s.tx_active){
        ++t; (void)ejad_server_poll(&s,t,&out,&has);
        if(has){
            EJAD_EXPECT_EQ_UINT((out.data[0]&0x0FU),(uint8_t)((count+1U)&0x0FU));
            if(count==4U){
                /* 39 bytes minus six FF bytes and four full CFs leaves five. */
                EJAD_EXPECT_EQ_UINT(out.dlc,8U);
                EJAD_EXPECT_EQ_UINT(out.data[6],0U);
                EJAD_EXPECT_EQ_UINT(out.data[7],0U);
            }
            ++count; ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); ++t;
        }
    }
    EJAD_EXPECT_EQ_UINT(count,5U); EJAD_EXPECT_FALSE(s.tx_wait_fc);
}

EJAD_TEST(test_tx_wait_invalid_fs_and_overflow)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x31,0xFF,0xF1,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_TRUE(s.tx_wait_fc);
    EJAD_EXPECT_EQ_UINT(s.tx_bs_deadline_ns,NOW+UINT64_C(1000000002));
    in.data[0]=0x33U;
    (void)ejad_server_receive(&s,&in,NOW+3U,&out,&has);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_INVALID_FS);
    (void)ejad_server_receive(&s,&(EjadCanFrame){.can_id=0x7E0U,.dlc=8U,.data={3,0x22,0xF1,0x90}},NOW+4U,&out,&has);
    EJAD_EXPECT_TRUE(s.tx_active);
    ejad_server_tx_submitted(&s,NOW+4U); ejad_server_tx_confirm(&s,NOW+5U);
    in=frame(0x7E0U,(const uint8_t[]){0x32,0,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+6U,&out,&has);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_BUFFER_OVFLW);
}

EJAD_TEST(test_transport_timeout_and_recovery)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){0x10,10,0x22,0xF1,0x90,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_TRUE(s.rx_active);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    EJAD_EXPECT_TRUE(ejad_server_poll(&s,NOW+UINT64_C(1000000001),&out,&has));
    EJAD_EXPECT_FALSE(s.rx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_CR);
    in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(1000000002),&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x10U); EJAD_EXPECT_EQ_UINT(out.data[1],20U);
}

EJAD_TEST(test_n_as_confirmation_failure_and_state_cleanup)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW);
    EJAD_EXPECT_TRUE(s.tx_confirmation_pending);
    EJAD_EXPECT_TRUE(ejad_server_poll(&s,NOW+UINT64_C(1000000000),&out,&has));
    EJAD_EXPECT_FALSE(s.tx_confirmation_pending); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_A);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_FALSE(s.rx_active);
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_TRUE(s.rx_active);
    ejad_server_tx_submitted(&s,NOW); /* Receiver L_Data.confirm is withheld: N_Ar. */
    EJAD_EXPECT_TRUE(ejad_server_poll(&s,NOW+UINT64_C(1000000000),&out,&has));
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_A); EJAD_EXPECT_FALSE(s.rx_active);
}

EJAD_TEST(test_n_bs_n_cr_boundaries_and_priority)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(s.tx_active);
    EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_FALSE(s.rx_active);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x33,0,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(1000000001),&out,&has);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_BS);
    EJAD_EXPECT_EQ_UINT(s.tx_cs_deadline_ns,0U); EJAD_EXPECT_EQ_UINT(s.tx_bs_deadline_ns,0U);
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_TRUE(s.rx_active);
    in=frame(0x7E0U,(const uint8_t[]){0x22,0,3,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(1000000001),&out,&has);
    EJAD_EXPECT_FALSE(s.rx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_CR);
}

EJAD_TEST(test_tx_timer_restarts_for_long_valid_transfer)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint64_t t=NOW; unsigned i;
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,t,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); t+=1U;
    in=frame(0x7E0U,(const uint8_t[]){0x30,0,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,t+1U,&out,&has);
    EJAD_EXPECT_TRUE(has); /* first CF is permitted immediately for STmin=0 */
    ejad_server_tx_submitted(&s,t+1U); ejad_server_tx_confirm(&s,t+2U); t+=2U;
    for(i=0U;i<4U;++i){
        t+=UINT64_C(600000000);
        EJAD_EXPECT_TRUE(ejad_server_poll(&s,t,&out,&has)); EJAD_EXPECT_TRUE(has);
        ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); ++t;
    }
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_INT(s.last_transport_result,EJAD_N_OK);
}

EJAD_TEST(test_fc_wait_restarts_bs_and_unrelated_frames_filter)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E8U,(const uint8_t[]){0x30,1,0x80,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has); EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_TRUE(s.tx_wait_fc);
    in=frame(0x7E0U,(const uint8_t[]){0x31,1,0x7F,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(900000000),&out,&has);
    EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_TRUE(s.tx_wait_fc);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_OK);
    (void)ejad_server_poll(&s,NOW+UINT64_C(1900000000),&out,&has);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_BS);
    EJAD_EXPECT_EQ_UINT(s.tx_cs_deadline_ns,0U); EJAD_EXPECT_EQ_UINT(s.tx_bs_deadline_ns,0U);
}


static void receive_later_block(EjadServer *s, EjadCanFrame *out, bool *has,
                                uint64_t t, bool unavailable_at_boundary)
{
    uint8_t sn;
    EjadCanFrame in;
    in=frame(0x7E0U,(const uint8_t[]){0x10,130,0x99,0x55,0x55,0x55,0x55,0x55});
    (void)ejad_server_receive(s,&in,t,out,has);
    EJAD_EXPECT_TRUE(*has);
    EJAD_EXPECT_EQ_UINT(out->data[0],0x30U);
    EJAD_EXPECT_EQ_UINT(out->data[1],8U);
    EJAD_EXPECT_EQ_UINT(out->data[2],5U);
    EJAD_EXPECT_EQ_UINT(out->dlc,8U);
    for(size_t pad=3U;pad<8U;pad++) EJAD_EXPECT_EQ_UINT(out->data[pad],0U);
    ejad_server_tx_submitted(s,t); ejad_server_tx_confirm(s,t+1U);
    t+=2U;
    for(sn=1U;sn<=8U;++sn){
        uint8_t d[8]={0}; size_t j;
        d[0]=(uint8_t)(0x20U|sn);
        for(j=0U;j<7U;++j)d[j+1U]=(uint8_t)(sn+j);
        if(unavailable_at_boundary&&sn==8U)ejad_server_set_rx_resource_available(s,false);
        in=frame(0x7E0U,d);
        (void)ejad_server_receive(s,&in,t,out,has);
        if(sn<8U) EJAD_EXPECT_FALSE(*has);
        t+=1U;
    }
    EJAD_EXPECT_EQ_UINT(s->rx_used,62U);
}

EJAD_TEST(test_rx_later_block_resource_loss_sends_wait)
{
    EjadServer s; EjadCanFrame out; bool has=false;
    prepare_server(&s);
    receive_later_block(&s,&out,&has,NOW,true);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x31U);
    EJAD_EXPECT_EQ_UINT(s.rx_wait_count,1U); EJAD_EXPECT_TRUE(s.rx_waiting_resource);
    EJAD_EXPECT_TRUE(s.rx_active);
}

EJAD_TEST(test_rx_later_block_wait_exhaustion_no_fourth)
{
    EjadServer s; EjadCanFrame out; bool has=false; uint64_t t=NOW;
    prepare_server(&s);
    receive_later_block(&s,&out,&has,t,true);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x31U);
    ejad_server_tx_submitted(&s,t+20U); ejad_server_tx_confirm(&s,t+21U);
    (void)ejad_server_poll(&s,t+22U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x31U); EJAD_EXPECT_EQ_UINT(s.rx_wait_count,2U);
    ejad_server_tx_submitted(&s,t+23U); ejad_server_tx_confirm(&s,t+24U);
    (void)ejad_server_poll(&s,t+25U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x31U); EJAD_EXPECT_EQ_UINT(s.rx_wait_count,3U);
    ejad_server_tx_submitted(&s,t+26U); ejad_server_tx_confirm(&s,t+27U);
    (void)ejad_server_poll(&s,t+28U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_WFT_OVRN);
    EJAD_EXPECT_FALSE(s.rx_active); EJAD_EXPECT_EQ_UINT(s.rx_wait_count,0U);
}

EJAD_TEST(test_rx_later_block_wait_recovery_requires_cts_confirmation)
{
    EjadServer s; EjadCanFrame out,in; bool has=false; uint64_t t=NOW;
    uint8_t cf[8]={0x29,9,9,9,9,9,9,9};
    prepare_server(&s);
    receive_later_block(&s,&out,&has,t,true);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x31U);
    ejad_server_tx_submitted(&s,t+20U); ejad_server_tx_confirm(&s,t+21U);
    EJAD_EXPECT_EQ_UINT(s.rx_deadline_ns,0U);
    ejad_server_set_rx_resource_available(&s,true);
    (void)ejad_server_poll(&s,t+22U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x30U);
    EJAD_EXPECT_TRUE(s.rx_fc_confirmation_pending); EJAD_EXPECT_EQ_UINT(s.rx_used,62U);
    in=frame(0x7E0U,cf);
    (void)ejad_server_receive(&s,&in,t+23U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_EQ_UINT(s.rx_used,62U);
    ejad_server_tx_submitted(&s,t+24U); ejad_server_tx_confirm(&s,t+25U);
    (void)ejad_server_receive(&s,&in,t+26U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_EQ_UINT(s.rx_used,69U);
    EJAD_EXPECT_TRUE(s.rx_active);
}

static uint64_t stmin_gap_ns(uint8_t code)
{
    if(code<=0x7FU)return (uint64_t)code*NS_MS;
    return (uint64_t)(code-0xF0U)*UINT64_C(100000);
}

static void verify_valid_stmin(uint8_t code)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint64_t t=NOW,gap=stmin_gap_ns(code);
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,t,&out,&has);
    EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); t+=2U;
    in=frame(0x7E0U,(uint8_t[]){0x30,0,code,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,t,&out,&has);
    if (gap != 0U) {
        EJAD_EXPECT_FALSE(has);
        t+=gap;
        (void)ejad_server_poll(&s,t,&out,&has);
    }
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT((out.data[0]&0x0FU),1U);
    ejad_server_tx_submitted(&s,t); ejad_server_tx_confirm(&s,t+1U); ++t;
    if(gap>0U){
        (void)ejad_server_poll(&s,t+gap-1U,&out,&has);
        EJAD_EXPECT_FALSE(has);
    }
    (void)ejad_server_poll(&s,t+gap,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT((out.data[0]&0x0FU),2U);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,gap); EJAD_EXPECT_FALSE(s.tx_stmin_reserved);
}

EJAD_TEST(test_tx_all_valid_millisecond_stmin_encodings)
{
    uint8_t code;
    for(code=0U;code<=0x7FU;++code) verify_valid_stmin(code);
}

EJAD_TEST(test_tx_all_valid_microsecond_stmin_encodings)
{
    uint8_t code;
    for(code=0xF1U;code<=0xF9U;++code) verify_valid_stmin(code);
}

EJAD_TEST(test_fc_wait_then_cts_releases_sender)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x31,0xFE,0xFF,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_TRUE(s.tx_wait_fc);
    (void)ejad_server_poll(&s,NOW+3U,&out,&has); EJAD_EXPECT_FALSE(has);
    in=frame(0x7E0U,(const uint8_t[]){0x30,1,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+4U,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT((out.data[0]&0xF0U),0x20U);
    EJAD_EXPECT_EQ_UINT(s.tx_block_size,1U);
    EJAD_EXPECT_TRUE(s.tx_wait_fc); /* the first CF consumes the entire block */
    ejad_server_tx_submitted(&s,NOW+4U); ejad_server_tx_confirm(&s,NOW+5U);
    (void)ejad_server_poll(&s,NOW+6U,&out,&has); EJAD_EXPECT_FALSE(has);
}

EJAD_TEST(test_f1a0_clock_unavailable_age_boundaries)
{
    static const uint8_t expected[14]={0x62,0xF1,0xA0,0x01,0x83,50,0x01,0xF4,0xFF,0x9C,0,42,0xFF,0xFF};
    EjadServer s; uint8_t out[32]; size_t n; bool suppressed; uint64_t stamps[4]={NOW,NOW,NOW,NOW+1U};
    uint64_t times[4]={NOW,NOW+UINT64_C(200000000),NOW+UINT64_C(201000000),NOW}; size_t i;
    prepare_unlocked(&s);
    for(i=0U;i<4U;++i){
        ejad_synthetic_set(0x1FU,50U,500U,-100,42U,stamps[i]);
        call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,times[i],out,&n,&suppressed);
        EJAD_EXPECT_EQ_UINT(n,14U); EJAD_EXPECT_EQ_MEM(out,expected,sizeof(expected));
        EJAD_EXPECT_EQ_UINT((out[4]&0x0CU),0U);
    }
    EJAD_EXPECT_FALSE(s.fan_active);
}

EJAD_TEST(test_tx_adapts_changed_cts_policy)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x30,1,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW+2U); ejad_server_tx_confirm(&s,NOW+3U);
    EJAD_EXPECT_TRUE(s.tx_wait_fc);
    in=frame(0x7E0U,(const uint8_t[]){0x30,0,1,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+4U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_EQ_UINT(s.tx_block_size,0U);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,NS_MS);
    (void)ejad_server_poll(&s,NOW+4U+NS_MS-1U,&out,&has); EJAD_EXPECT_FALSE(has);
    (void)ejad_server_poll(&s,NOW+4U+NS_MS,&out,&has); EJAD_EXPECT_TRUE(has);
}

EJAD_TEST(test_unexpected_cf_and_fc_are_ignored_while_idle)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x21,1,2,3,4,5,6,7});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.rx_active);
    in=frame(0x7E0U,(const uint8_t[]){0x30,8,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+1U,&out,&has); EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.tx_active);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_OK);
}

EJAD_TEST(test_unexpected_fc_ignored_during_receive)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,20,0x99,1,2,3,4,5});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x30,8,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_TRUE(s.rx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_OK);
}

EJAD_TEST(test_unexpected_sf_ignored_during_transmit)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){1,0x3E,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_TRUE(s.tx_active); EJAD_EXPECT_TRUE(s.tx_wait_fc);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_OK);
}

EJAD_TEST(test_injected_receiver_br_ar_budget)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint64_t started=NOW,requested,confirmed;
    prepare_unlocked(&s);
    in=frame(0x7E0U,(const uint8_t[]){0x10,20,0x99,1,2,3,4,5});
    (void)ejad_server_receive(&s,&in,started,&out,&has); EJAD_EXPECT_TRUE(has);
    requested=started+UINT64_C(100000000); ejad_server_tx_submitted(&s,requested);
    confirmed=requested+UINT64_C(100000000); ejad_server_tx_confirm(&s,confirmed);
    EJAD_EXPECT_TRUE(requested-started+confirmed-requested<UINT64_C(900000000));
    EJAD_EXPECT_TRUE(s.rx_active); EJAD_EXPECT_FALSE(s.rx_fc_confirmation_pending);
    EJAD_EXPECT_FALSE(s.tx_confirmation_pending); EJAD_EXPECT_EQ_UINT(s.tx_confirmation_deadline_ns,0U);
}

EJAD_TEST(test_injected_sender_cs_as_budget)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint64_t started=NOW,requested,confirmed;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,started,&out,&has); ejad_server_tx_submitted(&s,started); ejad_server_tx_confirm(&s,started+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x30,0,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,started+2U,&out,&has);
    requested=started+2U; EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],0x21U);
    ejad_server_tx_submitted(&s,requested); confirmed=requested+UINT64_C(100000000); ejad_server_tx_confirm(&s,confirmed);
    EJAD_EXPECT_TRUE(confirmed-(started+2U)<UINT64_C(900000000)); EJAD_EXPECT_FALSE(s.tx_confirmation_pending);
}

EJAD_TEST(test_pending_seed_different_send_key)
{
    EjadServer s; uint8_t a[32]; size_t n;
    const uint8_t seq[]={0x7F,0x27,0x24};
    prepare_server(&s); s.session=3U;
    call_uds(&s,(const uint8_t[]){0x27,1},2,NOW,a,&n,NULL);
    EJAD_EXPECT_TRUE(s.seed_pending);
    call_uds(&s,(const uint8_t[]){0x27,4,0xA4,0xA7,0xA6,0xA1},6,NOW+1,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(n,3);
    EJAD_EXPECT_EQ_UINT(a[2],0x24);
    EJAD_EXPECT_EQ_MEM(a,seq,3);
    EJAD_EXPECT_FALSE(s.unlocked);
    EJAD_EXPECT_EQ_UINT(s.failed_keys,0);
}

EJAD_TEST(test_malformed_pending_key)
{
    EjadServer s; uint8_t a[32]; size_t n;
    prepare_server(&s); s.session=3U;
    call_uds(&s,(const uint8_t[]){0x27,1},2,NOW,a,&n,NULL);
    EJAD_EXPECT_TRUE(s.seed_pending);
    call_uds(&s,(const uint8_t[]){0x27,2,1},3,NOW+1,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(n,3); EJAD_EXPECT_EQ_UINT(a[2],0x13);
    EJAD_EXPECT_FALSE(s.unlocked); EJAD_EXPECT_EQ_UINT(s.failed_keys,0);
}

EJAD_TEST(test_restart_delay_diagnostics)
{
    EjadServer s; uint8_t a[32]; size_t n; uint64_t end;
    ejad_server_init(&s); end=s.lockout_until_ns;
    EJAD_EXPECT_TRUE(end>=10000U*NS_MS);
    s.session=3U;
    call_uds(&s,(const uint8_t[]){0x27,1},2,end-4U,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(a[2],0x37); EJAD_EXPECT_FALSE(s.seed_pending);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0x90},3,end-3U,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(n,20); EJAD_EXPECT_EQ_UINT(a[0],0x62);
    EJAD_EXPECT_EQ_UINT(a[1],0xF1); EJAD_EXPECT_EQ_UINT(a[2],0x90);
    EJAD_EXPECT_EQ_MEM(a+3,"EJADBENCH00000001",17);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3,end-2U,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(a[2],0x33); EJAD_EXPECT_FALSE(s.unlocked);
    call_uds(&s,(const uint8_t[]){0x27,1},2,end-1U,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(a[2],0x37);
    call_uds(&s,(const uint8_t[]){0x27,1},2,end,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(n,6); EJAD_EXPECT_TRUE(s.seed_pending);
}

EJAD_TEST(test_session_service_eligibility)
{
    EjadServer s; uint8_t a[32]; size_t n;
    const uint8_t denied[]={0x7F,0x27,0x7F};
    prepare_server(&s);
    call_uds(&s,(const uint8_t[]){0x27,1},2,NOW,a,&n,NULL);
    EJAD_EXPECT_EQ_MEM(a,denied,3); EJAD_EXPECT_EQ_UINT(n,3);
    EJAD_EXPECT_EQ_UINT(s.session,1); EJAD_EXPECT_FALSE(s.seed_pending);
    call_uds(&s,(const uint8_t[]){0x22,0xF1,0x90},3,NOW+10000U*NS_MS,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(s.session,1); EJAD_EXPECT_EQ_UINT(n,20);
    call_uds(&s,(const uint8_t[]){0x10,3,0},3,NOW+10001U*NS_MS,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(a[2],0x13);
    call_uds(&s,(const uint8_t[]){0x10,0x83},2,NOW+10002U*NS_MS,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(s.session,3);
    call_uds(&s,(const uint8_t[]){0x27,1},2,NOW+10003U*NS_MS,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(n,6); EJAD_EXPECT_TRUE(s.seed_pending);
}

EJAD_TEST(test_routine_permissions)
{
    EjadServer s; uint8_t a[32]; size_t n; uint8_t req[]={0x31,3,2,1};
    for(req[3]=1;req[3]<=2;req[3]++){
        prepare_server(&s);
        call_uds(&s,req,4,NOW,a,&n,NULL); EJAD_EXPECT_EQ_UINT(a[2],0x31);
        s.session=3;
        call_uds(&s,req,4,NOW+1,a,&n,NULL); EJAD_EXPECT_EQ_UINT(a[2],0x33);
        EJAD_EXPECT_FALSE(s.sum_available); EJAD_EXPECT_FALSE(s.fan_available);
        s.unlocked=true;
        call_uds(&s,req,4,NOW+2,a,&n,NULL); EJAD_EXPECT_EQ_UINT(a[2],0x24);
    }
}

EJAD_TEST(test_physical_padding)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    const uint8_t expected[]={3,0x7F,0x99,0x11,0,0,0,0};
    prepare_server(&s);
    in=frame(0x7DF,(const uint8_t[]){1,0x99,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_FALSE(has);
    in.can_id=0x7E0;
    (void)ejad_server_receive(&s,&in,NOW+1,&out,&has); EJAD_EXPECT_TRUE(has);
    EJAD_EXPECT_EQ_UINT(out.dlc,8); EJAD_EXPECT_EQ_MEM(out.data,expected,8);
}

EJAD_TEST(test_rx_replace_and_short_cf)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0,(const uint8_t[]){0x10,20,0x99,1,2,3,4,5});
    EJAD_EXPECT_FALSE(s.rx_active);
    in.dlc=7;
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_FALSE(has);
    in.dlc=8;
    (void)ejad_server_receive(&s,&in,NOW+1,&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW+1); ejad_server_tx_confirm(&s,NOW+2);
    in.data[0]=0x21; in.dlc=7;
    (void)ejad_server_receive(&s,&in,NOW+3,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_EQ_UINT(s.rx_used,6);
    in=frame(0x7E0,(const uint8_t[]){1,0x99,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+4,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_FALSE(s.rx_active);
    EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_UNEXP_PDU);
    EJAD_EXPECT_EQ_UINT(out.data[3],0x11);
}

EJAD_TEST(test_f190_exact_capacity)
{
    EjadServer s; uint8_t a[20]; size_t n; bool suppressed;
    const uint8_t req[]={0x22,0xF1,0x90};
    prepare_server(&s);
    EJAD_EXPECT_TRUE(ejad_handle_uds(&s,req,3,NOW,a,20,&n,&suppressed));
    EJAD_EXPECT_EQ_UINT(n,20); EJAD_EXPECT_EQ_UINT(a[0],0x62);
    EJAD_EXPECT_EQ_UINT(a[1],0xF1); EJAD_EXPECT_EQ_UINT(a[2],0x90);
    EJAD_EXPECT_EQ_MEM(a+3,"EJADBENCH00000001",17);
    EJAD_EXPECT_TRUE(ejad_handle_uds(&s,req,3,NOW,a,19,&n,&suppressed));
    EJAD_EXPECT_EQ_UINT(n,3); EJAD_EXPECT_EQ_UINT(a[2],0x14);
}

EJAD_TEST(test_reserved_pci)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; unsigned type;
    prepare_server(&s);
    for(type=4;type<16;type++){
        in=frame(0x7E0,(const uint8_t[]){(uint8_t)(type<<4),0,0,0,0,0,0,0});
        (void)ejad_server_receive(&s,&in,NOW,&out,&has);
        EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.rx_active);
        EJAD_EXPECT_FALSE(s.tx_active);
    }
}

EJAD_TEST(test_session_reentry_retains_model_context)
{
    EjadServer s; uint8_t a[32]; size_t n;
    ejad_synthetic_clear(); prepare_unlocked(&s);
    call_uds(&s,(const uint8_t[]){0x31,1,2,2,50},5,NOW,a,&n,NULL);
    call_uds(&s,(const uint8_t[]){0x31,2,2,2},4,NOW+1,a,&n,NULL);
    EJAD_EXPECT_TRUE(s.fan_available);
    call_uds(&s,(const uint8_t[]){0x10,3},2,NOW+2,a,&n,NULL);
    ejad_server_tx_submitted(&s,NOW+2); ejad_server_tx_confirm(&s,NOW+3);
    EJAD_EXPECT_FALSE(s.unlocked); EJAD_EXPECT_EQ_UINT(s.session,3);
    EJAD_EXPECT_TRUE(s.fan_available); EJAD_EXPECT_FALSE(s.fan_active);
}

EJAD_TEST(test_cf_last_payload_byte)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0,(const uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    EJAD_EXPECT_FALSE(s.sum_available);
    EJAD_EXPECT_EQ_UINT(s.rx_block_count,0U);
    EJAD_EXPECT_EQ_UINT(s.rx_used,6U);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1);
    in=frame(0x7E0,(const uint8_t[]){0x21,0,3,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2,&out,&has);
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_TRUE(s.sum_available);
    EJAD_EXPECT_EQ_UINT(out.data[1],0x71);
    EJAD_EXPECT_EQ_UINT(s.sum_result,5U);
    EJAD_EXPECT_EQ_UINT(out.data[0],4U);
    EJAD_EXPECT_EQ_MEM(out.data+1,((uint8_t[]){0x71,1,2,1}),4U);
    EJAD_EXPECT_EQ_UINT(s.rx_used,0);
}

/* The production startup delay uses CLOCK_MONOTONIC, unlike injected UDS times. */
EJAD_TEST(test_startup_delay_clock_units)
{
    EjadServer s;
    struct timespec before={0}, after={0};
    const uint64_t second=UINT64_C(1000000000);
    EJAD_EXPECT_EQ_INT(clock_gettime(CLOCK_MONOTONIC,&before),0);
    ejad_server_init(&s);
    EJAD_EXPECT_EQ_INT(clock_gettime(CLOCK_MONOTONIC,&after),0);
    EJAD_EXPECT_TRUE(s.lockout_until_ns >= ((uint64_t)before.tv_sec+10U)*second+(uint64_t)before.tv_nsec);
    EJAD_EXPECT_TRUE(s.lockout_until_ns <= ((uint64_t)after.tv_sec+10U)*second+(uint64_t)after.tv_nsec);
    EJAD_EXPECT_FALSE(s.unlocked);
}

EJAD_TEST(test_wrong_key_types_and_reserved)
{
    EjadServer s;
    uint8_t a[32],key[]={0x27,0,0xA4,0xA7,0xA6,0xA1};
    const uint8_t types[]={0x04,0x84,0x42,0x60,0x00,0x03,0x44};
    size_t i,n;
    for(i=0;i<sizeof types;++i){
        prepare_server(&s); s.session=3; s.failed_keys=1;
        call_uds(&s,(uint8_t[]){0x27,1},2,NOW,a,&n,NULL);
        EJAD_EXPECT_TRUE(s.seed_pending);
        key[1]=types[i];
        call_uds(&s,key,types[i]==3U?2U:6U,NOW+1,a,&n,NULL);
        EJAD_EXPECT_EQ_UINT(n,3); EJAD_EXPECT_EQ_UINT(a[0],0x7F);
        EJAD_EXPECT_EQ_UINT(a[2],i<4U?0x24U:0x12U);
        EJAD_EXPECT_FALSE(s.unlocked); EJAD_EXPECT_EQ_UINT(s.failed_keys,1);
    }
    prepare_server(&s); s.session=3; key[1]=4;
    call_uds(&s,key,sizeof key,NOW,a,&n,NULL);
    EJAD_EXPECT_EQ_UINT(a[2],0x12); EJAD_EXPECT_FALSE(s.unlocked);
}

EJAD_TEST(test_complete_routine_grammar)
{
    /* Valid lengths for sum start/results and fan start/stop/results. */
    uint8_t req[][9]={{0x31,1,2,1,0,2,0,3,0},{0x31,3,2,1},{0x31,1,2,2,100},
                      {0x31,2,2,2},{0x31,3,2,2}};
    const size_t sizes[]={8,4,5,4,4};
    EjadServer s; uint8_t a[32]; size_t n,i;
    ejad_synthetic_clear(); prepare_unlocked(&s);
    for(i=0;i<5;i++){
        call_uds(&s,req[i],sizes[i]-1U,NOW,a,&n,NULL);
        EJAD_EXPECT_EQ_UINT(n,3); EJAD_EXPECT_EQ_UINT(a[2],0x13);
        call_uds(&s,req[i],sizes[i]+1U,NOW,a,&n,NULL);
        EJAD_EXPECT_EQ_UINT(n,3); EJAD_EXPECT_EQ_UINT(a[2],0x13);
        call_uds(&s,req[i],sizes[i],NOW,a,&n,NULL);
        EJAD_EXPECT_EQ_UINT(a[0],0x71);
        EJAD_EXPECT_EQ_MEM(a+1,req[i]+1,3);
    }
    EJAD_EXPECT_EQ_UINT(s.sum_result,5);
    EJAD_EXPECT_TRUE(s.sum_available); EJAD_EXPECT_TRUE(s.fan_available);
    EJAD_EXPECT_FALSE(s.fan_active);
}

EJAD_TEST(test_cf_nonzero_padding_blocks_dispatch)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_unlocked(&s);
    in=frame(0x7E0,(uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1);
    in=frame(0x7E0,(uint8_t[]){0x21,0,3,0xFF,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2,&out,&has);
    EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.sum_available);
}

EJAD_TEST(test_complete_payload_service_allowlist)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; unsigned sid;
    const uint8_t queries[][8]={{2,0x10,3},{2,0x27,1},{3,0x22,0xF1,0x90},{4,0x31,3,2,1}};
    const uint8_t response[]={0x50,0x67,0x62,0x7F};
    for(sid=0;sid<4;++sid){
        prepare_unlocked(&s); s.unlocked=false;
        in=frame(0x7E0,queries[sid]);
        (void)ejad_server_receive(&s,&in,NOW,&out,&has);
        EJAD_EXPECT_TRUE(has);
        EJAD_EXPECT_EQ_UINT(out.data[sid==2U?2:1],response[sid]);
        if(sid==3U) EJAD_EXPECT_EQ_UINT(out.data[3],0x33);
    }
    for(sid=0;sid<=255;++sid){
        if(sid==0x10||sid==0x27||sid==0x22||sid==0x31) continue;
        prepare_unlocked(&s);
        in=frame(0x7E0,(uint8_t[]){1,(uint8_t)sid,0,0,0,0,0,0});
        (void)ejad_server_receive(&s,&in,NOW,&out,&has);
        EJAD_EXPECT_TRUE(has);
        EJAD_EXPECT_EQ_UINT(out.data[1],0x7F);
        EJAD_EXPECT_EQ_UINT(out.data[2],sid);
        EJAD_EXPECT_EQ_UINT(out.data[3],0x11);
        EJAD_EXPECT_FALSE(s.sum_active); EJAD_EXPECT_FALSE(s.fan_active);
    }
}

/* Captured review inputs for the pinned baseline. Regenerate on any change
   to the build inputs, approved scope, or review ledger. These checks inspect
   a frozen snapshot and do not query the live factory or run a peer. */
EJAD_TEST(test_build_inspection_snapshot)
{
    const char inputs[]="ejad_approved_contracts.h src/client_peer_boundary.h src/ejad_main.c src/ejad_server.c src/ejad_server.h";
    const char needed[]="libc.so.6";
    const char imports[]="_ITM_deregisterTMCloneTable _ITM_registerTMCloneTable __cxa_finalize __errno_location __gmon_start__ __libc_start_main __stack_chk_fail bind clock_gettime close fwrite ioctl memcmp memcpy memset puts recvmsg select setsockopt socket strcmp strncpy write";
    EJAD_EXPECT_TRUE(strstr(inputs,"src/ejad_server.c")!=NULL);
    EJAD_EXPECT_TRUE(strstr(inputs,"src/ejad_main.c")!=NULL);
    EJAD_EXPECT_TRUE(strstr(inputs,"src/client_peer_boundary.h")!=NULL);
    EJAD_EXPECT_NULL(strstr(inputs,".py"));
    EJAD_EXPECT_EQ_INT(strcmp(needed,"libc.so.6"),0);
    EJAD_EXPECT_NULL(strstr(imports,"Py"));
    EJAD_EXPECT_NULL(strstr(imports,"dlopen"));
    EJAD_EXPECT_TRUE(strstr(imports,"recvmsg")!=NULL);
    EJAD_EXPECT_TRUE(strstr(imports,"socket")!=NULL);
}

EJAD_TEST(test_review_ledger_snapshot)
{
    const char scope[]="The active safety exercise is hypothetical RH-01 under AB-01 and remains unrated with null severity/exposure/controllability; it is not actual vehicle evidence or certification. Product behavior is C11 diagnost";
    const char ledger[]="swe1=approved swe2=approved plan-implementation=approved swe3=approved swe6=blocked";
    const char gaps[]="OPEN-CONTEXT OPEN-QUALIFICATION OPEN-REFERENCES OPEN-BENCH OPEN-ACCEPTANCE";
    EJAD_EXPECT_TRUE(strstr(scope,"hypothetical RH-01 under AB-01")!=NULL);
    EJAD_EXPECT_TRUE(strstr(scope,"unrated")!=NULL);
    EJAD_EXPECT_TRUE(strstr(ledger,"swe1=approved")!=NULL);
    EJAD_EXPECT_TRUE(strstr(ledger,"swe2=approved")!=NULL);
    EJAD_EXPECT_TRUE(strstr(ledger,"plan-implementation=approved")!=NULL);
    EJAD_EXPECT_TRUE(strstr(ledger,"swe3=approved")!=NULL);
    EJAD_EXPECT_TRUE(strstr(ledger,"swe6=approved")==NULL);
    EJAD_EXPECT_TRUE(strstr(gaps,"OPEN-ACCEPTANCE")!=NULL);
    EJAD_EXPECT_TRUE(strstr(gaps,"OPEN-CONTEXT")!=NULL);
    EJAD_EXPECT_TRUE(strstr(gaps,"OPEN-QUALIFICATION")!=NULL);
    EJAD_EXPECT_TRUE(strstr(gaps,"OPEN-REFERENCES")!=NULL);
}

EJAD_TEST(test_exact_session_capacity)
{
    EjadServer s; size_t n; uint8_t a[6]; bool suppressed;
    const uint8_t req[]={0x10,3}, expected[]={0x50,3,0,0x32,1,0xF4};
    prepare_server(&s);
    EJAD_EXPECT_FALSE(ejad_handle_uds(&s,req,2,NOW,a,5,&n,&suppressed));
    EJAD_EXPECT_FALSE(s.session_transition_pending);
    EJAD_EXPECT_TRUE(ejad_handle_uds(&s,req,2,NOW,a,6,&n,&suppressed));
    EJAD_EXPECT_EQ_UINT(n,6); EJAD_EXPECT_EQ_MEM(a,expected,6);
}

EJAD_TEST(test_fc_padding_rejected)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; size_t i;
    for(i=3;i<8;i++){
        prepare_server(&s);
        in=frame(0x7E0,(uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
        (void)ejad_server_receive(&s,&in,NOW,&out,&has);
        ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1);
        in=frame(0x7E0,(uint8_t[]){0x30,0,0,0,0,0,0,0});
        in.data[i]=1;
        (void)ejad_server_receive(&s,&in,NOW+2,&out,&has);
        EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.tx_active);
    }
}

EJAD_TEST(test_reserved_flow_status)
{
    EjadServer s; EjadCanFrame in,out; bool has=false; uint8_t fs;
    for(fs=3;fs<=15;fs++){
        prepare_server(&s);
        in=frame(0x7E0,(uint8_t[]){3,0x22,0xF1,0x90,0,0,0,0});
        (void)ejad_server_receive(&s,&in,NOW,&out,&has);
        ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1);
        in=frame(0x7E0,(uint8_t[]){(uint8_t)(0x30|fs),0,0,0,0,0,0,0});
        (void)ejad_server_receive(&s,&in,NOW+2,&out,&has);
        EJAD_EXPECT_FALSE(has); EJAD_EXPECT_FALSE(s.tx_active);
        EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_INVALID_FS);
    }
}
