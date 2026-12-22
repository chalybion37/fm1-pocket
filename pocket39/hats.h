/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include "energy.h"
static inline unsigned hats_auto(unsigned bar,unsigned energy,uint32_t key){
 uint32_t dice=salt32(key+(bar>>4)*73);
 unsigned n=energy<43||((dice>>8)%4==0&&energy<68)?2:1;
 return (bar&15)==16-n&&dice%100<(energy<43?95:energy>=68?32:76)?n:0;
}
static inline unsigned hats_voice(unsigned lane,unsigned s,unsigned original,unsigned left,uint32_t key){
 if(left==1&&s>=14)return 0;
 if(left==1&&s==10)return lane==6?75:0;
 if(lane!=2)return 0;
 if(s%4==2)return 84+((key>>s)&15);
 if(s%4==0)return 57;
 return original&&((key>>s)&1)?39:0;
}
