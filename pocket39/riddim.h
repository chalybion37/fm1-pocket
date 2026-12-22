/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
static inline void riddim_step(unsigned bar,unsigned s,unsigned seed,uint8_t v[8],char section){
    static const uint8_t pickup[4]={6,11,14,7};
    unsigned odd=bar&1;
    for(unsigned i=0;i<8;i++)v[i]=0;
    if(!s)v[0]=128;
    if(section=='U'){
        if((!odd||s<12)&&s%(odd?2:4)==0)v[3]=54+4*s;
        if(s==2||s==6)v[6]=s==2?78:88;
        if(odd&&s==11)v[4]=88;
        return;
    }
    if(s==8){v[3]=128;v[1]=113;}
    if(section=='X'){
        if(s==6)v[2]=68;
        if(odd&&s==14)v[4]=78;
        return;
    }
    if(s==8)v[0]=112;
    if(s%4==2)v[2]=s%8==2?108:83;
    if(s==(section=='B'?10:2))v[6]=90;
    if(s==(odd?13:5))v[4]=74;
    if(section=='B'){
        if(s==(odd?11:6))v[0]=101;
        if(s==(odd?3:15))v[5]=76;
    }else if(odd&&s==pickup[(seed+bar/4)%4])v[0]=100;
    if(bar%4==3){
        if(s==12)v[7]=96;
        if(s==13)v[3]=65;
        if(s==15)v[4]=88;
    }
}
