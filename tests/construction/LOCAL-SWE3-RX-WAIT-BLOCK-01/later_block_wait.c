#include "ejad_server.h"
#include <stdio.h>
#include <string.h>

static unsigned failures;
static void check(bool ok, const char *name)
{
    if (ok) (void)printf("PASS %s\n", name);
    else { (void)fprintf(stderr, "FAIL %s\n", name); ++failures; }
}
static void confirm(EjadServer *s, uint64_t t)
{
    ejad_server_tx_submitted(s,t);
    ejad_server_tx_confirm(s,t+1U);
}
static void first_frame(EjadServer *s, uint64_t t, EjadCanFrame *out, bool *has)
{
    EjadCanFrame in={0x7E0U,8U,{0x10U,130U,0x99U,0x55U,0x55U,0x55U,0x55U,0x55U}};
    (void)ejad_server_receive(s,&in,t,out,has);
}
static void cf(EjadServer *s, uint8_t sn, uint64_t t, EjadCanFrame *out, bool *has)
{
    EjadCanFrame in;
    (void)memset(&in,0x55,sizeof(in));
    in.can_id=0x7E0U;in.dlc=8U;in.data[0]=(uint8_t)(0x20U|sn);
    (void)ejad_server_receive(s,&in,t,out,has);
}
int main(void)
{
    EjadServer s;EjadCanFrame out;bool has=false;uint64_t t=UINT64_C(30000000000);unsigned i;
    ejad_server_init(&s);
    first_frame(&s,t,&out,&has);
    check(has&&out.data[0]==0x30U,"initial ready receiver sends CTS");
    confirm(&s,t+1U);t+=3U;
    for(i=1U;i<=8U;++i){if(i==8U)ejad_server_set_rx_resource_available(&s,false);cf(&s,(uint8_t)i,t+i,&out,&has);}
    check(has&&out.data[0]==0x31U&&s.rx_waiting_resource&&s.rx_wait_count==1U,
          "resource loss at later BS=8 boundary sends first WAIT");
    confirm(&s,t+10U);t+=20U;
    (void)ejad_server_poll(&s,t,&out,&has);
    check(has&&out.data[0]==0x31U&&s.rx_wait_count==2U,"later boundary sends second WAIT");
    confirm(&s,t+1U);t+=2U;
    (void)ejad_server_poll(&s,t,&out,&has);
    check(has&&out.data[0]==0x31U&&s.rx_wait_count==3U,"later boundary sends third WAIT");
    confirm(&s,t+1U);t+=2U;
    (void)ejad_server_poll(&s,t,&out,&has);
    check(!has&&!s.rx_active&&s.last_transport_result==EJAD_N_WFT_OVRN,
          "later boundary exhausts WFTmax without a fourth WAIT");

    ejad_server_init(&s);has=false;t+=10U;
    first_frame(&s,t,&out,&has);confirm(&s,t+1U);t+=3U;
    for(i=1U;i<=8U;++i){if(i==8U)ejad_server_set_rx_resource_available(&s,false);cf(&s,(uint8_t)i,t+i,&out,&has);}
    check(has&&out.data[0]==0x31U&&s.rx_wait_count==1U,
          "second transfer enters WAIT at later block");
    confirm(&s,t+10U);t+=20U;ejad_server_set_rx_resource_available(&s,true);
    (void)ejad_server_poll(&s,t,&out,&has);
    check(has&&out.data[0]==0x30U&&s.rx_active&&!s.rx_waiting_resource,
          "resource recovery issues CTS");
    cf(&s,9U,t+1U,&out,&has);
    check(!has&&s.rx_used==62U&&s.rx_next_sn==9U,
          "CF before CTS confirmation is ignored");
    confirm(&s,t+2U);t+=3U;cf(&s,9U,t,&out,&has);
    check(!has&&s.rx_used==69U&&s.rx_next_sn==10U,
          "CF accepted after CTS confirmation");
    (void)printf("%u later-block WAIT checks failed\n",failures);
    return failures?1:0;
}
