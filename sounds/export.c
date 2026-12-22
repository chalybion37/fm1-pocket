#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "evolve.h"
#define TRACKS 8
#define PLAT_FILE_HEAD 32
typedef struct {unsigned a,b,c;} plat_file_t;
#define plat_file_data(x) NULL
#define plat_file_size(x) 0
static int clamp(int x,int a,int b){return x<a?a:x>b?b:x;}
#include "decoder.inc"
int main(void){
 static unsigned char buf[KIT_COPY];
 FILE *f=fopen("Pocket.drk","rb");
 assert(f && kit_directory(buf,fread(buf,1,sizeof buf,f),samples));
 for(unsigned m=0;m<=9;m++)
 for(unsigned b=0;b<32;b++)
 for(unsigned s=0;s<16;s++)
 for(unsigned i=0;i<8;i++){
   unsigned v=groove(i,s,b,m,b,pocket[i]);
   assert(v<=128);
   if(!m) assert(v==128*((pocket[i]>>s)&1u));
   if((!i&&!s)||(i==3&&s==8)) assert(v==128);
 }
 for(unsigned i=0;i<8;i++){
   sample_start(i);
   for(unsigned j=0;j<24000;j++){
     int16_t a=sample_render(&sample_voices[i]);
     fwrite(&a,2,1,stdout);
   }
 }
 for(unsigned t=0;t<4096;t++)for(unsigned i=0;i<8;i++)
   putchar(groove(i,t%16,t/16,5,13,pocket[i]));
}
