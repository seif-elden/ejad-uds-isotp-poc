#include "ejad_server.h"
#include <stdio.h>
#include <string.h>

static int failures;
static void expect(int ok, const char *name)
{
    if (ok) {
        (void)printf("PASS %s\n", name);
    } else {
        (void)printf("FAIL %s\n", name);
        ++failures;
    }
}

static void confirm_tx(EjadServer *s, uint64_t request_ns, uint64_t confirmation_ns)
{
    ejad_server_tx_submitted(s, request_ns);
    ejad_server_tx_confirm(s, confirmation_ns);
}

static void uds(EjadServer *s, const uint8_t *q, size_t qn,
                uint64_t now, uint8_t *a, size_t *an)
{
    bool suppressed = false;
    (void)ejad_handle_uds(s, q, qn, now, a, 4095U, an, &suppressed);
}

int main(void)
{
    static const uint8_t absent[] = {0x62,0xF1,0xA0,0x01,0x80,0,0,0,0,0,0,0,0xFF,0xFF};
    static const uint8_t invalid[] = {0x62,0xF1,0xA0,0x01,0x81,0,0,0,0,0,0,0,0xFF,0xFF};
    static const uint8_t valid[] = {0x62,0xF1,0xA0,0x01,0x83,0x32,0x01,0xF4,0xFF,0x9C,0x00,0x2A,0xFF,0xFF};
    static const uint8_t sum_start[] = {0x31,0x01,0x02,0x01,0x00,0x02,0x00,0x03};
    static const uint8_t sum_stop[] = {0x31,0x02,0x02,0x01};
    static const uint8_t sum_results[] = {0x31,0x03,0x02,0x01};
    uint8_t ans[4095]; size_t an=0U; bool sup=false; EjadServer s; uint64_t now=UINT64_C(20000000000);
    EjadCanFrame in,out; bool has=false;

    ejad_server_init(&s);s.session=3U;s.unlocked=true;
    ejad_synthetic_clear();uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,now,ans,&an);
    expect(an==sizeof(absent)&&memcmp(ans,absent,sizeof(absent))==0,"F1A0 absent 14-byte vector");
    ejad_synthetic_set(0x0FU,50U,500U,-100,42U,now);
    uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,now,ans,&an);
    expect(an==sizeof(invalid)&&memcmp(ans,invalid,sizeof(invalid))==0,"F1A0 incomplete present-invalid vector");
    ejad_synthetic_set(0x1FU,101U,500U,-100,42U,now);
    uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,now,ans,&an);
    expect(an==sizeof(invalid)&&memcmp(ans,invalid,sizeof(invalid))==0,"F1A0 out-of-range present-invalid vector");
    ejad_synthetic_set(0x1FU,50U,500U,-100,42U,now);
    uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,now,ans,&an);
    expect(an==sizeof(valid)&&memcmp(ans,valid,sizeof(valid))==0,"F1A0 valid 14-byte vector");

    uds(&s,(const uint8_t[]){0x22,0xF1,0x90,0x12,0x34},5U,now,ans,&an);
    expect(an==20U&&ans[0]==0x62U&&ans[1]==0xF1U&&ans[2]==0x90U,"mixed supported and unsupported DIDs");
    uds(&s,sum_start,sizeof(sum_start),now,ans,&an);
    expect(an==4U&&memcmp(ans,(const uint8_t[]){0x71,0x01,0x02,0x01},4U)==0,"RID 0201 exact four-byte start response");
    uds(&s,sum_stop,sizeof(sum_stop),now,ans,&an);
    expect(an==3U&&ans[2]==0x12U&&!s.sum_active&&s.sum_available,"RID 0201 completes synchronously; stop remains unsupported");
    uds(&s,sum_results,sizeof(sum_results),now,ans,&an);
    expect(an==8U&&memcmp(ans,(const uint8_t[]){0x71,0x03,0x02,0x01,0,0,0,5},8U)==0,"RID 0201 start-to-results retained result");
    ejad_synthetic_clear();
    uds(&s,(const uint8_t[]){0x31,0x01,0x02,0x02,50},5U,now,ans,&an);
    expect(an==10U&&memcmp(ans,(const uint8_t[]){0x71,0x01,0x02,0x02,50,0,0,0,0,0x80},10U)==0,"RID 0202 synthetic start response");
    uds(&s,(const uint8_t[]){0x31,0x02,0x02,0x02},4U,now,ans,&an);
    expect(an==10U&&ans[0]==0x71U&&ans[1]==2U&&ans[4]==0U,"RID 0202 stop keeps RID-local result");
    uds(&s,(const uint8_t[]){0x31,0x03,0x02,0x02},4U,now,ans,&an);
    expect(an==10U&&ans[0]==0x71U&&ans[1]==3U,"RID 0202 results available after stop");
    ejad_synthetic_set(0x1FU,60U,600U,0,43U,now+1U);
    uds(&s,(const uint8_t[]){0x31,0x03,0x02,0x02},4U,now+1U,ans,&an);
    expect(an==3U&&ans[2]==0x24U&&s.sum_available,"synthetic context invalidates RID 0202 only");
    ejad_synthetic_set(0x1FU,50U,500U,-100,42U,now+2U);
    uds(&s,(const uint8_t[]){0x31,0x01,0x02,0x02,50},5U,now+2U,ans,&an);
    expect(an==10U&&memcmp(ans,(const uint8_t[]){0x71,1,2,2,50,1,0xF4,0xFF,0x9C,0x81},10U)==0,"RID 0202 valid model feedback fields");
    uds(&s,(const uint8_t[]){0x31,0x02,0x02,0x02},4U,now+3U,ans,&an);
    expect(an==10U&&ans[4]==0U&&ans[9]==0x81U,"RID 0202 stop preserves valid observed feedback");

    s.session=1U;s.unlocked=false;
    uds(&s,(const uint8_t[]){0x31,0x03,0x02,0x01},4U,now,ans,&an);
    expect(an==3U&&ans[2]==0x31U,"RID 0201 unavailable in default session returns NRC 31");
    s.session=3U;
    uds(&s,(const uint8_t[]){0x31,0x03,0x02,0x01},4U,now,ans,&an);
    expect(an==3U&&ans[2]==0x33U,"locked routine returns NRC 33 before control execution");

    s.unlocked=true;
    {
        const uint8_t short_security[1] = {0x27U};
        const uint8_t short_routine[1] = {0x31U};
        bool short_suppressed = true;
        an = 0U;
        expect(ejad_handle_uds(&s, short_security, sizeof(short_security), now,
                               ans, sizeof(ans), &an, &short_suppressed) &&
               an == 3U && memcmp(ans, (const uint8_t[]){0x7F,0x27,0x13}, 3U) == 0 &&
               !short_suppressed && s.unlocked,
               "one-byte SecurityAccess returns unsuppressed length NRC without state change");
        short_suppressed = true;
        an = 0U;
        expect(ejad_handle_uds(&s, short_routine, sizeof(short_routine), now,
                               ans, sizeof(ans), &an, &short_suppressed) &&
               an == 3U && memcmp(ans, (const uint8_t[]){0x7F,0x31,0x13}, 3U) == 0 &&
               !short_suppressed && s.unlocked,
               "one-byte RoutineControl returns unsuppressed length NRC without state change");
    }
    uds(&s,(const uint8_t[]){0x10,0x81},2U,now,ans,&an);
    expect(an==0U&&s.session==1U&&!s.unlocked,"suppressed positive session transition applies without a response");
    uds(&s,(const uint8_t[]){0x10,0x83},2U,now,ans,&an);
    expect(an==0U&&s.session==3U,"suppressed positive extended-session transition");

    uds(&s,(const uint8_t[]){0x10,0x01},2U,now,ans,&an);
    expect(an==6U&&ans[0]==0x50U&&ans[1]==1U&&s.session==3U&&s.session_transition_pending,"session change waits for response confirmation");
    confirm_tx(&s,now,now+1U);
    expect(s.session==1U&&!s.unlocked,"session transition commits after response confirmation");
    uds(&s,(const uint8_t[]){0x22,0xF1,0xA0},3U,now,ans,&an);
    expect(an==3U&&ans[2]==0x31U,"F1A0 unavailable in default session");

    ejad_server_init(&s);s.session=3U;s.lockout_until_ns=now-1U;
    uds(&s,(const uint8_t[]){0x27,0x01},2U,now,ans,&an);
    expect(an==6U&&memcmp(ans,(const uint8_t[]){0x67,0x01,0x01,0x02,0x03,0x04},6U)==0,"demonstration security seed response");
    uds(&s,(const uint8_t[]){0x27,0x02,0xA4,0xA7,0xA6,0xA1},6U,now,ans,&an);
    expect(an==2U&&ans[0]==0x67U&&ans[1]==2U&&s.unlocked,"demonstration key unlocks level 01");

    ejad_server_init(&s);s.session=3U;s.unlocked=true;
    (void)memset(&in,0,sizeof(in));in.dlc=8U;in.data[0]=1U;in.data[1]=0x3EU;
    in.can_id=UINT32_C(0x800007E0);
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(!has&&!s.rx_active,"extended identifier sharing the 11-bit value is rejected");
    in.can_id=UINT32_C(0x400007E0);
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(!has&&!s.rx_active,"remote frame sharing the 11-bit value is rejected");
    in.can_id=0x7E0U;in.data[0]=3U;in.data[1]=0x22U;in.data[2]=0xF1U;in.data[3]=0xA0U;
    expect(ejad_server_receive(&s,&in,now,&out,&has)&&has&&out.data[0]==0x10U&&out.data[1]==14U,"raw CAN SF request enters UDS and emits ISO-TP FF response");
    ejad_server_tx_submitted(&s,now);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E8U;in.dlc=8U;
    (void)ejad_server_receive(&s,&in,now+1U,&out,&has);
    expect(!has&&s.tx_active&&s.tx_wait_fc,"unrelated CAN identifier is filtered without aborting TX");
    in.can_id=0x7E0U;in.data[0]=0x30U;in.data[1]=0U;in.data[2]=0x80U;
    (void)ejad_server_receive(&s,&in,now+2U,&out,&has);
    expect(!has&&s.tx_active&&s.tx_stmin_ns==UINT64_C(5000000),"FC is ignored until outgoing FF confirmation");
    ejad_server_tx_confirm(&s,now+3U);
    (void)ejad_server_receive(&s,&in,now+4U,&out,&has);
    expect(!has&&s.tx_active&&s.tx_stmin_ns==UINT64_C(127000000),"reserved STmin decodes to 127 ms after confirmation");
    expect(ejad_server_poll(&s,now+UINT64_C(126000000),&out,&has)&&!has,"STmin minimum is not shortened");
    expect(ejad_server_poll(&s,now+UINT64_C(127000005),&out,&has)&&has&&((out.data[0]&0xF0U)==0x20U),"CF sent after confirmation-anchored reserved STmin");

    ejad_server_init(&s);s.session=3U;s.unlocked=true;ejad_synthetic_clear();
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=3U;in.data[1]=0x22U;in.data[2]=0xF1U;in.data[3]=0xA0U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==0x10U&&out.data[1]==14U,"raw CAN request invokes F1A0 handler and emits response FF");
    ejad_server_tx_submitted(&s,now);
    { uint8_t assembled[14];(void)memcpy(assembled,&out.data[2],6U);
      (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;in.data[0]=0x30U;in.data[1]=1U;in.data[2]=0U;
      (void)ejad_server_receive(&s,&in,now+1U,&out,&has);
      expect(!has&&s.tx_active&&s.tx_wait_fc,"FC is ignored before outgoing FF confirmation");
      ejad_server_tx_confirm(&s,now+2U);
      (void)ejad_server_receive(&s,&in,now+3U,&out,&has);
      expect(has&&out.data[0]==0x21U,"ISO-TP response CF sequence starts at one with BS=1");
      confirm_tx(&s,now+4U,now+5U);
      (void)memcpy(&assembled[6],&out.data[1],7U);
      (void)ejad_server_poll(&s,now+6U,&out,&has);
      expect(!has&&s.tx_wait_fc,"sender waits at negotiated block boundary");
      (void)ejad_server_receive(&s,&in,now+7U,&out,&has);
      expect(has&&out.data[0]==0x22U,"sender resumes at next CTS and wraps CF sequence");
      confirm_tx(&s,now+7U,now+8U);
      assembled[13]=out.data[1];
      expect(memcmp(assembled,absent,sizeof(absent))==0,"wire response reassembles to the exact absent F1A0 vector");
    }

    ejad_server_init(&s);s.session=3U;s.unlocked=true;
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=0x10U;in.data[1]=8U;in.data[2]=0x31U;in.data[3]=0x01U;in.data[4]=0x02U;in.data[5]=0x01U;in.data[6]=0U;in.data[7]=2U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==0x30U&&s.rx_active,"FF starts bounded receive and sends CTS");
    ejad_server_tx_submitted(&s,now);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E8U;in.dlc=8U;
    (void)ejad_server_receive(&s,&in,now+1U,&out,&has);
    expect(s.rx_active,"unrelated ID does not abort active RX");
    in.can_id=0x7E0U;in.data[0]=0x21U;in.data[1]=0U;in.data[2]=3U;
    (void)ejad_server_receive(&s,&in,now+2U,&out,&has);
    expect(!has&&s.rx_active,"request CF is held until server CTS confirmation");
    ejad_server_tx_confirm(&s,now+3U);
    (void)ejad_server_receive(&s,&in,now+4U,&out,&has);
    expect(has&&out.data[0]==4U&&out.data[1]==0x71U&&out.data[2]==1U&&out.data[3]==2U&&out.data[4]==1U,"complete reassembled UDS request reaches routine handler");

    ejad_server_init(&s);(void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=0x10U;in.data[1]=10U;in.data[2]=0x22U;in.data[3]=0xF1U;in.data[4]=0x90U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==0x30U&&s.rx_active,"FF starts bounded receive and sends CTS");
    confirm_tx(&s,now,now+1U);
    expect(ejad_server_poll(&s,now+UINT64_C(1000000001),&out,&has)&&!s.rx_active&&s.last_transport_result==EJAD_N_TIMEOUT_CR,"N_Cr timeout clears partial payload with N_TIMEOUT_Cr");

    ejad_server_init(&s);s.session=3U;s.unlocked=true;s.s3_deadline_ns=now;
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=4U;in.data[1]=0x31U;in.data[2]=3U;in.data[3]=2U;in.data[4]=1U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==3U&&memcmp(&out.data[1],(const uint8_t[]){0x7F,0x31,0x31},3U)==0&&
           s.session==1U&&!s.unlocked&&!s.sum_active,
           "raw request at S3 boundary expires session before UDS dispatch");

    ejad_server_init(&s);s.session=3U;s.unlocked=true;
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=3U;in.data[1]=0x22U;in.data[2]=0xF1U;in.data[3]=0x90U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    confirm_tx(&s,now,now+1U);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;in.data[0]=0x30U;
    (void)ejad_server_receive(&s,&in,now+UINT64_C(1000000001),&out,&has);
    expect(!has&&!s.tx_active&&s.last_transport_result==EJAD_N_TIMEOUT_BS,
           "N_Bs expiry takes priority over FC at the same event boundary");

    ejad_server_init(&s);s.session=3U;s.unlocked=true;
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=0x10U;in.data[1]=8U;in.data[2]=0x31U;in.data[3]=1U;in.data[4]=2U;in.data[5]=1U;in.data[6]=0U;in.data[7]=2U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);confirm_tx(&s,now,now+1U);
    in.data[0]=0x21U;in.data[1]=0U;in.data[2]=3U;
    (void)ejad_server_receive(&s,&in,now+UINT64_C(1000000001),&out,&has);
    expect(!has&&!s.rx_active&&s.last_transport_result==EJAD_N_TIMEOUT_CR,
           "N_Cr expiry takes priority over CF at the same event boundary");

    ejad_server_init(&s);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=2U;in.data[1]=0x10U;in.data[2]=3U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&s.session_transition_pending,"session response awaits link confirmation");
    ejad_server_tx_submitted(&s,now);
    ejad_server_tx_confirm(&s,now+UINT64_C(1000000000));
    expect(!s.tx_confirmation_pending&&!s.session_transition_pending&&
           s.last_transport_result==EJAD_N_TIMEOUT_A&&s.session==1U,
           "late L_Data confirmation times out with N_TIMEOUT_A and no session commit");

    /* SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED:
     * once a reserved encoding selects 127 ms, a later CTS cannot shorten it. */
    ejad_server_init(&s);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=5U;in.data[1]=0x22U;in.data[2]=0xF1U;in.data[3]=0x90U;in.data[4]=0xF1U;in.data[5]=0x90U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==0x10U&&out.data[1]==39U,"repeated F190 starts a multi-block response for transfer-scoped STmin check");
    confirm_tx(&s,now,now+1U);
    (void)memset(in.data,0,sizeof(in.data));in.data[0]=0x30U;in.data[1]=1U;in.data[2]=0x80U;
    (void)ejad_server_receive(&s,&in,now+2U,&out,&has);
    expect(!has&&s.tx_stmin_reserved&&s.tx_stmin_ns==UINT64_C(127000000),"reserved STmin selects 127 ms for this transfer");
    (void)ejad_server_poll(&s,now+UINT64_C(127000003),&out,&has);
    expect(has&&((out.data[0]&0xF0U)==0x20U),"first CF is emitted after reserved STmin");
    confirm_tx(&s,now+UINT64_C(127000003),now+UINT64_C(127000004));
    in.data[1]=1U;in.data[2]=0U;
    (void)ejad_server_receive(&s,&in,now+UINT64_C(127000005),&out,&has);
    expect(!has&&s.tx_stmin_reserved&&s.tx_stmin_ns==UINT64_C(127000000),"subsequent CTS cannot shorten reserved STmin fallback");
    (void)ejad_server_poll(&s,now+UINT64_C(254000006),&out,&has);
    expect(has&&((out.data[0]&0xF0U)==0x20U),"later-block CF observes retained 127 ms separation");

    /* SR-TRANSPORT-TIMERS-CHK-N-CS-N-AS and SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS:
     * each valid CF interval below 900 ms may continue a transfer longer than 1 s. */
    ejad_server_init(&s);
    (void)memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;
    in.data[0]=5U;in.data[1]=0x22U;in.data[2]=0xF1U;in.data[3]=0x90U;in.data[4]=0xF1U;in.data[5]=0x90U;
    (void)ejad_server_receive(&s,&in,now,&out,&has);
    expect(has&&out.data[0]==0x10U&&out.data[1]==39U,"long-transfer timer regression starts repeated-DID response");
    confirm_tx(&s,now,now+1U);
    (void)memset(in.data,0,sizeof(in.data));in.data[0]=0x30U;in.data[1]=0U;in.data[2]=0U;
    (void)ejad_server_receive(&s,&in,now+UINT64_C(600000000),&out,&has);
    expect(has&&((out.data[0]&0xF0U)==0x20U),"first CF follows CTS after 600 ms");
    confirm_tx(&s,now+UINT64_C(600000000),now+UINT64_C(600000001));
    (void)ejad_server_poll(&s,now+UINT64_C(1200000000),&out,&has);
    expect(has&&((out.data[0]&0xF0U)==0x20U)&&s.last_transport_result==EJAD_N_OK,"second CF continues after a fresh 600 ms interval");
    confirm_tx(&s,now+UINT64_C(1200000000),now+UINT64_C(1200000001));
    (void)ejad_server_poll(&s,now+UINT64_C(1800000000),&out,&has);
    expect(has&&((out.data[0]&0xF0U)==0x20U)&&s.last_transport_result==EJAD_N_OK,"third CF is not aborted by the prior interval deadline");

    (void)sup;
    if(failures!=0){(void)printf("%d focused checks failed\n",failures);return 1;}
    (void)printf("All focused construction checks passed\n");return 0;
}
