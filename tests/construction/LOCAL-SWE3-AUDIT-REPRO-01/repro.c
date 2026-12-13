#include "ejad_server.h"
#include <stdio.h>
#include <string.h>

static const uint64_t base = UINT64_C(20000000000);
static void start(EjadServer *s)
{
    EjadCanFrame in = {0x7E0,8,{5,0x22,0xF1,0x90,0xF1,0x90,0,0}}, out;
    bool has;
    ejad_server_init(s);
    (void)ejad_server_receive(s,&in,base,&out,&has);
    ejad_server_tx_submitted(s,base);
    ejad_server_tx_confirm(s,base+1);
}

int main(void)
{
    EjadServer s;
    EjadCanFrame fc = {0x7E0,8,{0x30,0,0,0,0,0,0,0}}, out;
    bool has;
    int failures = 0;
    start(&s);
    (void)ejad_server_receive(&s,&fc,base+UINT64_C(600000000),&out,&has);
    ejad_server_tx_submitted(&s,base+UINT64_C(600000000));
    ejad_server_tx_confirm(&s,base+UINT64_C(600000001));
    (void)ejad_server_poll(&s,base+UINT64_C(1200000000),&out,&has);
    ejad_server_tx_submitted(&s,base+UINT64_C(1200000000));
    ejad_server_tx_confirm(&s,base+UINT64_C(1200000001));
    (void)ejad_server_poll(&s,base+UINT64_C(1800000000),&out,&has);
    printf("long_transfer: third_CF=%d active=%d result=%u; expected third_CF=1 result=0\n",has,s.tx_active,s.last_transport_result);
    if (!has || s.last_transport_result != EJAD_N_OK) ++failures;

    start(&s);
    fc.data[1]=1; fc.data[2]=0x80;
    (void)ejad_server_receive(&s,&fc,base+2,&out,&has);
    (void)ejad_server_poll(&s,base+UINT64_C(127000003),&out,&has);
    ejad_server_tx_submitted(&s,base+UINT64_C(127000003));
    ejad_server_tx_confirm(&s,base+UINT64_C(127000004));
    fc.data[2]=0;
    (void)ejad_server_receive(&s,&fc,base+UINT64_C(127000005),&out,&has);
    printf("reserved_STmin_next_block: immediate_CF=%d stmin_ns=%llu; expected immediate_CF=0 stmin_ns=127000000\n",has,(unsigned long long)s.tx_stmin_ns);
    if (has || s.tx_stmin_ns != UINT64_C(127000000)) ++failures;
    return failures ? 1 : 0;
}
