/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
static inline void organic_step(unsigned bar,unsigned s,unsigned seed,unsigned m,uint8_t v[8],char section){
 const char c=section=='I'?'0':section=='X'||section=='O'?'3':section=='B'?'4':section=='H'?'2':section=='R'?'5':'1';
 unsigned p=bar%8,quiet=c=='0'||c=='3',strong=c=='2'||c=='4'||c=='5';
 unsigned answer=c=='4'||(p&1);
 for(unsigned i=0;i<8;i++)v[i]=0;
 if(!s)v[0]=125;
 if(s==4)v[3]=quiet?76:108;
 if(s==12)v[3]=quiet?83:118;
 /* Keep seed zero and the backbeat intact. Alternate understated hat
  * accents even when the arrangement is pinned to a quiet section. */
 if(s==2)v[2]=seed&1?56:84;
 if(s==10)v[2]=seed&1?99:73;
 if(quiet){if(s==(p%2?14:6))v[5]=68;return;}
 if(s==(m?7:6))v[0]=100;
 if(s==((seed&2)?(m?10:11):(m?11:9)))v[0]=109;
 if(s==6)v[2]=65;
 if(s==14)v[2]=85;
 if(m){
  if(answer){
   if(s==3)v[0]=85;
   if(s==9)v[4]=87;
   if(s==13)v[5]=77;
  }else{
   if(s==5)v[4]=81;
   if(s==15)v[2]=62;
  }
  if(strong){
   if(s==1)v[5]=69;
   if(s==10)v[7]=88;
   if(s==14)v[0]=82;
  }
  if(p%4==3&&s>=5&&s<=7)v[2]=s==5?70:s==6?92:60;
 }else{
  if((p%4==0||c=='5')&&s==3+4*(seed%3))v[4]=76;
  if(answer){
   if(s==5)v[5]=66;
   if(s==11&&v[4]<72)v[4]=72;
  }
  if(strong){
   if(s==14)v[6]=74;
   if(s==3)v[5]=73;
   if(s==7)v[3]=38;
  }
 }
 if(p==7){
  if(s==10)v[7]=91;
  if(s==11)v[4]=79;
  if(m&&s==13)v[3]=55;
 }
}
