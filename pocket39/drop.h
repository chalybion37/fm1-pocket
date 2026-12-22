/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
/* 16 steps per bar. Start at bar zero. Eight one-shot voices, Q7 levels. */
static inline void drop_step(unsigned bar, unsigned s, unsigned seed, uint8_t v[8]){
    static const uint16_t kick[8]={
      0x0441,0x4821,0x0481,0x1049,0x0849,0x4481,0x2821,0x0441
    };
    for(unsigned i=0;i<8;i++)v[i]=0;
    const unsigned b=bar%24;
    if(b<4 || b==14 || b==15){
        if((b==3||b==15)&&s>=12)return;
        unsigned stage=b<4?b:(b-14)*2;
        unsigned stride=stage==0?4:stage==3?1:2;
        if(!(s%4))v[0]=118;
        if(!(s%stride))v[3]=44+stage*13+s*3;
        if(s%4==2)v[6]=69;
        if((b==3||b==15)&&s==11)v[7]=115;
        return;
    }
    if(b==12||b==13){
        if(!s)v[0]=104;
        if(s==8)v[3]=94;
        if(s==6||s==14)v[2]=68+(s==14)*6;
        return;
    }
    unsigned second=b>=16, local=b-(second?16:4), pos=local%4;
    if(kick[pos+second*4]&(1u<<s))v[0]=s?114:128;
    if(s==8){v[3]=128;v[1]=119;}
    if(!pos&&!s)v[6]=119;
    if(s&&!(s%2))v[2]=s%4?99:60;
    if(pos%2&&s==14)v[6]=85;
    if(s==7&&((seed+local/4)&1))v[3]=39;
    if(second&&((0xA028u>>s)&1))v[2]=65;
    if(pos==3){
        if(s==13)v[3]=75;
        if(s>=14)v[7]=s==14?100:77;
    }
}
