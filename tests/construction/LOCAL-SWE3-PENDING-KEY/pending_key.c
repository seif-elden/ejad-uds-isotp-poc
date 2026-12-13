#include "ejad_server.h"
#include <stdio.h>
#include <string.h>

static int check(uint8_t type, bool pending, size_t len, uint8_t nrc)
{
    EjadServer s;
    uint8_t reply[32]={0}, key[]={0x27,type,0xA4,0xA7,0xA6,0xA1};
    const uint8_t seed[]={0x27,1}, expected[]={0x7F,0x27,nrc};
    size_t n=0;
    bool suppressed=false;
    ejad_server_init(&s);
    s.session=3;
    s.lockout_until_ns=0;
    s.failed_keys=1;
    if (pending && (!ejad_handle_uds(&s,seed,sizeof seed,1,reply,sizeof reply,&n,&suppressed)
                    || !s.seed_pending || n!=6 || reply[0]!=0x67)) return 1;
    if (!ejad_handle_uds(&s,key,len,2,reply,sizeof reply,&n,&suppressed)
        || n!=3 || memcmp(reply,expected,3) || suppressed || s.unlocked || s.failed_keys!=1) {
        fprintf(stderr,"type=%02X pending=%d NRC=%02X expected=%02X\n",type,pending,reply[2],nrc);
        return 1;
    }
    printf("PASS pending=%d type=%02X length=%zu NRC=%02X locked counter unchanged\n",pending,type,len,nrc);
    return 0;
}

int main(void)
{
    int failures=0;
    failures+=check(0x04,true,6,0x24);
    failures+=check(0x84,true,6,0x24);
    failures+=check(0x42,true,6,0x24);
    failures+=check(0x60,true,6,0x24);
    failures+=check(0x04,false,6,0x12);
    failures+=check(0x03,true,2,0x12);
    failures+=check(0x44,true,6,0x12);
    failures+=check(0x00,true,6,0x12);
    failures+=check(0x02,true,5,0x13);
    failures+=check(0x02,false,6,0x24);
    return failures!=0;
}
