#include "ejad_server.h"
#include <stdio.h>
#include <string.h>
static int failures;
static void ck(bool ok,const char *s){if(ok)(void)puts(s);else{(void)fprintf(stderr,"FAIL %s\n",s);++failures;}}
static void confirm(EjadServer *s,uint64_t t){ejad_server_tx_submitted(s,t);ejad_server_tx_confirm(s,t+1U);}
int main(void){EjadServer s;EjadCanFrame in,out;bool has=false;uint64_t t=UINT64_C(30000000000);
 ejad_server_init(&s);ejad_server_set_rx_resource_available(&s,false);memset(&in,0,sizeof(in));in.can_id=0x7E0U;in.dlc=8U;in.data[0]=0x10U;in.data[1]=16U;in.data[2]=0x22U;in.data[3]=0xF1U;in.data[4]=0x90U;
 (void)ejad_server_receive(&s,&in,t,&out,&has);ck(has&&out.data[0]==0x31U&&s.rx_wait_count==1U&&s.rx_waiting_resource,"receiver sends first FC.WAIT on resource delay");confirm(&s,t+1U);t+=2U;
 (void)ejad_server_poll(&s,t,&out,&has);ck(has&&out.data[0]==0x31U&&s.rx_wait_count==2U,"receiver sends second FC.WAIT");confirm(&s,t+1U);t+=2U;
 (void)ejad_server_poll(&s,t,&out,&has);ck(has&&out.data[0]==0x31U&&s.rx_wait_count==3U,"receiver sends third FC.WAIT");confirm(&s,t+1U);t+=2U;
 (void)ejad_server_poll(&s,t,&out,&has);ck(!has&&!s.rx_active&&s.last_transport_result==EJAD_N_WFT_OVRN,"receiver exhausts WFTmax with no fourth WAIT");
 ejad_server_init(&s);ejad_server_set_rx_resource_available(&s,false);t+=10U;in.data[1]=8U;in.data[2]=0x10U;in.data[3]=3U;in.data[4]=1U;in.data[5]=2U;in.data[6]=3U;in.data[7]=4U;
 (void)ejad_server_receive(&s,&in,t,&out,&has);ck(has&&out.data[0]==0x31U,"receiver enters WAIT before recovery");confirm(&s,t+1U);ejad_server_set_rx_resource_available(&s,true);t+=2U;
 (void)ejad_server_poll(&s,t,&out,&has);ck(has&&out.data[0]==0x30U&&s.rx_active&&!s.rx_waiting_resource,"ready receiver resumes with CTS");confirm(&s,t+1U);t+=2U;
 in.data[0]=0x21U;in.data[1]=5U;in.data[2]=6U;in.data[3]=0U;in.data[4]=0U;in.data[5]=0U;in.data[6]=0U;in.data[7]=0U;
 (void)ejad_server_receive(&s,&in,t,&out,&has);ck(has&&!s.rx_active&&out.data[0]==3U&&out.data[1]==0x7FU&&out.data[2]==0x10U&&out.data[3]==0x13U,"resource recovery accepts CF only after CTS and dispatches complete PDU");
 return failures?1:0;}
