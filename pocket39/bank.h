/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
#include "energy.h"
typedef struct {uint16_t kicks, snares, hats, accents; uint8_t bpm, family;} Style;
static const Style bank[26]={
 {0x0441,0x1010,0x5555,0x4288,94,0}, /* BOOM BAP */
 {0x0481,0x1010,0x6464,0x8848,132,1}, /* UK GARAGE */
 {0x0401,0x0100,0x5555,0x5048,140,2}, /* DUBSTEP */
 {0x0441,0x9010,0x6d6d,0x2282,168,3}, /* JUNGLE */
 {0x0401,0x1010,0x5555,0x8888,174,3}, /* DRUM AND BASS */
 {0x0449,0x1010,0x45a5,0x2202,126,3}, /* BREAKBEAT */
 {0x1111,0x1010,0x4444,0x0808,122,1}, /* DUB TECHNO */
 {0x8421,0x0810,0x9249,0x2084,112,4}, /* POLYRHYTHMS */
 {0x4209,0x1010,0x6565,0x0882,86,0}, /* DILLA */
 {0x0481,0x1010,0x4545,0x8208,78,0}, /* LO FI */
 {0x0949,0x1010,0x5555,0x8480,96,0}, /* EAST COAST */
 {0x4941,0x1010,0x5454,0x8088,100,0}, /* WEST COAST */
 {0x4221,0x1010,0x5d5d,0x8480,76,0}, /* SOUTHERN */
 {0x4841,0x0100,0x5655,0x2088,144,2}, /* MEMPHIS */
 {0x2481,0x0100,0xd555,0x0a08,142,2}, /* TRAP */
 {0x8821,0x4100,0x4949,0x2084,140,2}, /* DRILL */
 {0x1111,0x1010,0xc545,0x0888,156,1}, /* PHONK */
 {0x2089,0x1020,0x4929,0x8044,91,4}, /* ABSTRACT */
 {0x0241,0x1010,0x5d5d,0x80a0,88,0}, /* JAZZ HOP */
 {0x0441,0x0100,0x5454,0x4828,140,2}, /* US DROP */
 {0x0449,0x1010,0x5555,0xc280,96,4}, /* BONHAM */
 {0x0101,0x0100,0x4444,0x48c0,140,2}, /* RIDDIM */
 {0x0241,0x1010,0x4444,0x0888,82,4}, /* CANOPY */
 {0x0881,0x1010,0xc444,0x2228,87,4}, /* MYCELIUM */
 {0x0481,0x1010,0x4444,0x8a08,74,4}, /* UNDERTOW */
 {0x0481,0x1010,0x5555,0x8800,92,0}, /* SHAOLIN */
};
static const char style_labels[26][15]={"BOOM BAP","UK GARAGE","DUBSTEP","JUNGLE","DRUM AND BASS","BREAKBEAT","DUB TECHNO","POLYRHYTHMS","DILLA","LO FI","EAST COAST","WEST COAST","SOUTHERN","MEMPHIS","TRAP","DRILL","PHONK","ABSTRACT","JAZZ HOP","US DROP","BONHAM","RIDDIM","CANOPY","MYCELIUM","UNDERTOW","SHAOLIN"};

static const char plans[12][8]={"IAAHBXHR","HABHAXBR","ABABXUHR","IAUXHBHR","AAXBHAXR","IBHAUXAR","AABXAHBR","IABUAHHR","HAXBABHR","IAXABHBR","ABHXUHAR","UABAHXBR"};
static inline void bank_step(unsigned id,unsigned bar,unsigned s,unsigned seed,uint8_t v[8],char c){
 const Style *p=bank+id;
 unsigned bit=1u<<s;

 unsigned spare=c=='X'||c=='I',busy=c=='H'||c=='B';
 unsigned h=salt32(seed+id*97u+(bar/4)*37u+s*101u);
 for(unsigned i=0;i<8;i++)v[i]=0;
 if(id==25){
  /* A two-bar staggered kick figure. Keep the backbeat bare. */
  unsigned motif=salt32(seed+bar/8*47u),odd=bar&1;
  if(!s)v[0]=126;
  if(s==4||s==12)v[3]=s==4?115:125;
  if(s==2||s==10)v[2]=80+(h%13);
  if(s==6||s==14)v[2]=58+(h%12);
  if(c=='X'){if(s==12)v[3]=0;return;}
  if(s==(odd?9:10))v[0]=odd?112:101;
  if(spare)return;
  if(s==(odd?6:7))v[0]=odd?78:115;
  if((s==0||s==8||s==4||s==12)&&h%6)v[2]=50+h%15;
  if(s==11&&odd)v[3]=40;
  if(s==3&&!odd&&(motif&1))v[3]=37;
  if(s==15&&bar%4==1)v[0]=86;
  if(busy&&s==13&&!odd)v[4]=55;
  if(busy&&s==14&&odd)v[6]=61;
  if(bar%4==3&&s>=13){
   v[2]=0;
   if(bar%8!=7&&s==14)v[(motif&2)?0:3]=76;
   if(bar%8==7&&s==13)v[3]=53;
  }
  return;
 }
 if(id==24){
  unsigned phase=bar%8,odd=phase&1;
  if(!s)v[0]=126;
  if(s==4)v[3]=spare?84:105;
  if(s==12)v[3]=spare?96:122;
  if(s==2)v[2]=74;
  if(s==10)v[2]=65;
  if(spare){if(odd&&s==6)v[5]=56;return;}
  if(s==6)v[2]=54;
  if(s==14)v[2]=80;
  if(phase!=7&&s==(odd?9:7))v[0]=112;
  if(!odd){
   if(s==10)v[0]=84;
   if(s==3)v[4]=72;
   if(s==5)v[5]=51;
  }else if(phase!=7){
   if(s==11)v[4]=67;
   if(s==13+(seed+bar/8)%3)v[5]=63;
  }
  if((busy||c=='R')&&phase!=7){
   if(s==12)v[1]=60;
   if(s==6)v[6]=62;
   if(odd&&s==3)v[0]=72;
  }
  if(phase==7){if(s==9)v[7]=78;if(s==11)v[4]=60;}
  return;
 }
 if(c=='U'&&bar%4==3&&s>=12&&p->family==2)return;
 if((p->kicks&bit)&&(!spare||!s))v[0]=s?109:128;
 if(p->snares&bit){v[3]=s==15?74:123;if(!spare&&s!=15)v[1]=id==20?31:83;}
 if((p->hats&bit)&&(!spare||s%4==2))v[2]=s%4==2?108:72+h%16;
 if(spare){
  if(c=='X'&&p->family==3)v[3]=s==8?127:0;
  return;
 }
 if(c=='U'&&!(s%(bar%4==3?2:4)))v[3]=54+s*3;
 if(busy){
  if((p->accents&bit)&&h%3==0&&!v[3])v[0]=89;
  if(s%4==3)v[5]=64;
  if(s==14)v[6]=91;
  if((p->family==3||p->family==2)&&(s&1)&&h%4==0)v[2]=60;
  if(s==5&&id==20)v[7]=83;
 }
 if(id==7&&(bar*16+s)%3==0)v[4]=83;
 if(c=='R'&&s==0)v[6]=108;
 if(bar%4==3&&s>=13&&c!='R'&&h%3==1)v[4+(h>>8)%4]=79;
}
