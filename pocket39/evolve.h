/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
static const uint16_t pocket[8]={0x401,0x100,0x5555,0x100,0x40,0x2000,0,0};
static unsigned mix_seed(uint32_t x){
    x ^= x>>16;
    x *= 0x7feb352du;
    x ^= x>>15;
    return x;
}
/* Q7 gain. A two-bar conversation repeats with a changed ending. */
static unsigned groove(unsigned lane,unsigned s,unsigned bar_no,unsigned amount,
                       unsigned seed,uint16_t mask){
    unsigned hit=(mask>>s)&1u;
    if(!amount || lane==1 || (lane==0 && s==0) || (lane==3 && s==8))
        return hit*128;
    unsigned b=bar_no&7;
    unsigned motif=mix_seed(7919u*seed+(bar_no>>3)+17u);
    unsigned r=mix_seed(motif+31*s+lane*701+(b&1)*293);
    if(b==7 && s>=12 && amount>=4){
        if(s==15) return 0;
        static const uint8_t ends[4][3]={{3,3,7},{7,5,3},{3,4,5},{5,3,3}};
        return lane==ends[motif&3][s-12]? 70+20*(s-12):0;
    }
    if(hit){
        if(lane==2 && s%4==0 && (r%25)<amount) return 0;
        return lane==2 ? (s%4==2?116:78)+(r%12):128;
    }
    if(!b) return 0;
    if(lane==0 && b%2 && s==((motif&4)?6:14) && amount>=6) return 106;
    if(lane==3 && (s==7 || s==11) && r%17<amount) return 42;
    if(lane==2 && s%2 && r%26<amount) return 54+r%25;
    if(lane==6 && b==4 && s==2) return 88;
    if(lane>=4 && s%4==3 && (b&1)){
        unsigned k=mix_seed(motif+s);
        if(lane==4+((k+(b>=5))%2) && k%12<amount) return 66+k%36;
    }
    if(b==3 && s>=13 && amount>=3 && lane==(s==14?7:3)) return 55+(s-13)*21;
    return 0;
}
