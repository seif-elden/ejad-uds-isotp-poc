#include "ejad_server.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    EjadServer s;
    EjadCanFrame in={0x7E0,8,{0x10,130,0x99,0x55,0x55,0x55,0x55,0x55}},out;
    const uint64_t t=UINT64_C(30000000000);
    bool has=false;
    unsigned i;
    ejad_server_init(&s);
    (void)ejad_server_receive(&s,&in,t,&out,&has);
    if(!has||out.data[0]!=0x30)return 2;
    ejad_server_tx_submitted(&s,t);
    ejad_server_tx_confirm(&s,t+1);
    for(i=1;i<=8;++i){
        memset(in.data,0x55,sizeof(in.data));in.data[0]=(uint8_t)(0x20U|i);
        if(i==8)ejad_server_set_rx_resource_available(&s,false);
        (void)ejad_server_receive(&s,&in,t+1+i,&out,&has);
    }
    printf("block boundary: resource_available=%d has_frame=%d PCI=0x%02X waiting_resource=%d wait_count=%u\n",
           s.rx_resource_available,has,out.data[0],s.rx_waiting_resource,s.rx_wait_count);
    printf("expected: WAIT PCI=0x31, waiting_resource=1, wait_count=1\n");
    return has&&out.data[0]==0x31&&s.rx_waiting_resource&&s.rx_wait_count==1?0:1;
}
