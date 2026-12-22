/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
static uint32_t salt32(uint32_t x){
 x=(x^(x>>16))*0x7feb352du;
 x=(x^(x>>15))*0x846ca68bu;
 return x^(x>>16);
}
static int floor_div(int x,int y){return x/y-((x%y)<0);}
static int marker(unsigned i,uint32_t key,unsigned dj){
 static const uint8_t marks[2][9]={{45,51,59,53,42,48,63,55,45},{23,43,62,41,73,53,91,64,23}};
 int n=marks[dj][i];
 if(!i||i==8)return n;
 return n+(int)(salt32(key+i*13)%(dj?17:7))-(dj?8:3);
}
/* Once per bar. pos < length. Depth 85, midpoint 50. */
static unsigned wave_level(unsigned pos,unsigned length,uint32_t key,unsigned dj){
 unsigned phase=pos*2048/length,i=phase/256,u=phase%256;
 int ease=(int)(u*u*(768-2*u)/65536);
 int a=marker(i,key,dj),b=marker(i+1,key,dj);
 int value=a+floor_div((b-a)*ease,256);
 if(dj){
  int q=pos%32,span=4+salt32(key+pos/32)%9;
  value+=floor_div((8-(q<16?16-q:q-16))*span,8);
 }
 value=50+floor_div((value-50)*85+50,100);
 return value<0?0:value>100?100:(unsigned)value;
}
static unsigned dynamic_level(unsigned lane,unsigned s,unsigned v,unsigned amount,unsigned dj){
 if(!v||(!lane&&(!s||!dj))||(lane==3&&v>=75))return v;
 int bias=(int)amount-50;
 if(amount<32 && (lane==5||lane==6||(lane==2&&(s&1))))return 0;
 if(amount<42 && (lane==4||lane==7)&&(s&1))return 0;
 unsigned scaled=(v*(unsigned)(128+bias)+64)/128;
 return scaled>128?128:scaled;
}
