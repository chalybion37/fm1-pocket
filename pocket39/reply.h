/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include <stdint.h>
#ifdef PLAT_HOST
#include <string.h>
#endif
enum { EDIT, ANSWER, ECHO, GAPS, MIRROR };
typedef struct { uint8_t in[16],out[16]; } Reply;

static void respond(Reply *r,unsigned mode){
    unsigned count=0,first=0;
    memset(r->out,0,16);
    for(unsigned s=0;s<16;s++) if(r->in[s]){
        if(!count) first=s;
        count++;
    }
    for(unsigned s=0;s<16;s++){
        unsigned hit=r->in[s];
        if(!hit) continue;
        if(mode==ECHO) r->out[s]=hit;
        if(mode==MIRROR) r->out[15-s]=hit;
        if(mode==GAPS){
            for(unsigned j=1;j<16;j++){
                unsigned k=(s+j)%16;
                if(r->in[k]) break;
                if(!r->out[k]){r->out[k]=16u<<((s+first)%2);break;}
            }
        }
        if(mode==ANSWER){
            unsigned lane=0;
            while(!(hit & (1u<<lane))) ++lane;
            unsigned voice=1u<<((lane+2)%8);
            if(count==1){
                r->out[s]=voice;
                r->out[(s+2)%16]=32;
                r->out[(s+3)%16]=128;
            }else{
                unsigned k=(s+2)%16;
                r->out[k]|=voice;
                if(s==first) r->out[s]|=16;
            }
        }
    }
    memset(r->in,0,16);
}
