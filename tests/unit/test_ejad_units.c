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
    call_uds(&s,(const uint8_t[]){0x10,0x81},2U,NOW+2U,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,0U); EJAD_EXPECT_EQ_UINT(s.session,1U);
    EJAD_EXPECT_TRUE(suppressed);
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
    s.s3_deadline_ns=s.lockout_until_ns+UINT64_C(1000000000);
    call_uds(&s,(const uint8_t[]){0x27,1},2U,s.lockout_until_ns,out,&n,&suppressed);
    EJAD_EXPECT_EQ_UINT(n,6U); EJAD_EXPECT_EQ_UINT(out[0],0x67U);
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
            ejad_server_tx_submitted(&s,NOW+2U+(uint64_t)i);
            ejad_server_tx_confirm(&s,NOW+3U+(uint64_t)i);
            has=false;
        }
    }
    EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[0],3U);
    EJAD_EXPECT_EQ_MEM(&out.data[1],unknown_nrc,sizeof(unknown_nrc));
    EJAD_EXPECT_FALSE(s.rx_active);
}

EJAD_TEST(test_tx_flow_control_block_size_and_reserved_stmin)
{
    EjadServer s; EjadCanFrame in,out; bool has=false;
    prepare_server(&s);
    in=frame(0x7E0U,(const uint8_t[]){5,0x22,0xF1,0x90,0xF1,0x90,0,0});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); EJAD_EXPECT_TRUE(has); EJAD_EXPECT_EQ_UINT(out.data[1],39U);
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x30,1,0x80,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+2U,&out,&has); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,UINT64_C(127000000)); EJAD_EXPECT_TRUE(s.tx_stmin_reserved);
    (void)ejad_server_poll(&s,NOW+UINT64_C(127000003),&out,&has); EJAD_EXPECT_TRUE(has);
    ejad_server_tx_submitted(&s,NOW+UINT64_C(127000003)); ejad_server_tx_confirm(&s,NOW+UINT64_C(127000004));
    in.data[1]=1U; in.data[2]=0U;
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(127000005),&out,&has); EJAD_EXPECT_FALSE(has);
    EJAD_EXPECT_EQ_UINT(s.tx_stmin_ns,UINT64_C(127000000));
    (void)ejad_server_poll(&s,NOW+UINT64_C(254000006),&out,&has); EJAD_EXPECT_TRUE(has);
    EJAD_EXPECT_EQ_UINT((out.data[0]&0x0FU),2U);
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
    ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
    in=frame(0x7E0U,(const uint8_t[]){0x33,0,0,0,0,0,0,0});
    (void)ejad_server_receive(&s,&in,NOW+UINT64_C(1000000001),&out,&has);
    EJAD_EXPECT_FALSE(s.tx_active); EJAD_EXPECT_EQ_UINT(s.last_transport_result,EJAD_N_TIMEOUT_BS);
    prepare_server(&s); in=frame(0x7E0U,(const uint8_t[]){0x10,8,0x31,1,2,1,0,2});
    (void)ejad_server_receive(&s,&in,NOW,&out,&has); ejad_server_tx_submitted(&s,NOW); ejad_server_tx_confirm(&s,NOW+1U);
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
}

