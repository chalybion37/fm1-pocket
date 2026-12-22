/* SPDX-License-Identifier: MPL-2.0 */
/* Delay memory at half rate. Four damped combs and two serial allpasses.
 * Generation counters avoid bulk-clearing the buffers in an audio interrupt. */
static int16_t dub31[16384],room31[4][1000],diff31[2][263];
static int damp31[4],reverb31,echo31,thin31,dark31,volume31;
static unsigned roomtime31,time31,delay31,repeat31,fxmask,mod31,amount31;
/* Scrub the existing half-rate history. No extra sample buffer.
 * The dry clock and drum engine run continuously under both gestures. */
static unsigned scrub32,lag32,fade32,brake32,span32;
static int last32;
#include "stereo.h"
#include "pads40.h"
static void startfx31(void){
    reset40();
    sideLP36=sideHP36=wetSide36=0;limit36=1024;
    scrub32=lag32=fade32=brake32=last32=0;
    roomtime31=time31=amount31=mod31=0;reverb31=echo31=thin31=dark31=volume31=0;
    for(int i=0;i<4;i++)damp31[i]=0;
}
static void block31(unsigned frames){
    mixBlock36();fxmask=get_word(&keys31);
    delay31=clamp(992250/song.bpm,1,16383);
    repeat31=330750/song.bpm;
    padsBlock40(fxmask,repeat31);
    unsigned gesture=fxmask&512?2u:fxmask&256?1u:0u;
    if(gesture!=scrub32){
        if(gesture){lag32=brake32=fade32=0;span32=repeat31>8000?8000:repeat31;}
        scrub32=gesture;
    }
    if(fxmask&1u) mod31=clamp(mod31+frames*song.bpm,0,10584000);
    else mod31=mod31>frames*4400u?mod31-frames*4400u:0;
    amount31=mod31/10336;
    pitch31=16384-amount31*8;
}
static int clip31(int x){return clamp(x,-32767,32767);}
static int effects31(int x){
    unsigned keys=fxmask;
    if((keys&(2|4|64))||amount31)side36=0;
    if(keys&2){thin31+=(x-thin31)>>4;x-=thin31;}
    if(keys&4)x=clip31(x*3);
    if(fx31[4]){
        int m=x<0?-x:x;
        volume31+=(m-volume31)>>(m>volume31?5:11);
        int limit=20000-195*fx31[4];
        if(volume31>limit){
            int g=256-(volume31-limit)*192/volume31;
            x=(x*g)>>8;side36=(side36*g)>>8;
        }
    }
    x=x*(100+(int)fx31[5]*2)/100;
    side36=clamp(side36*(100+(int)fx31[5]*2)/100,-262144,262143);
    x=clamp(x,-262144,262143);
    int send=fx31[6];
    if(keys&16)send=78;
    if((int)amount31/13>send)send=amount31/13;
    unsigned t=time31>>1;
    if(!(time31&1)){
        unsigned dist=loop40?loop40:delay31;
        echo31=t>=dist?dub31[(t-dist)&16383]*4:0;
        int d=loop40&&t>=dist?echo31:x+((keys&8)?echo31/2:0);
        dub31[t&16383]=clip31(d>>2);
        if(send){
            unsigned rt=roomtime31++;
            static const unsigned delay[]={631,733,853,977,151,263};
            int wet=0;wetSide36=0;
            for(unsigned i=0;i<4;i++){
                unsigned j=rt%delay[i];int tap=rt>=delay[i]?room31[i][j]:0;
                damp31[i]+=(tap-damp31[i])>>1;
                room31[i][j]=clip31((x>>3)+(damp31[i]*(100+fx31[7]))/220);wet+=tap;wetSide36+=(i&1)?tap:-tap;
            }
            for(unsigned i=0;i<2;i++){
                unsigned n=delay[4+i],j=rt%n;
                int tap=rt>=n?diff31[i][j]:0;
                int out=tap-(wet>>1);diff31[i][j]=clip31(wet+(out>>1));wet=out;
            }
            reverb31=wet;
        }else if(roomtime31){roomtime31=0;reverb31=wetSide36=0;for(unsigned i=0;i<4;i++)damp31[i]=0;}
    }
    ++time31;
    if(scrub32){
        int wet=0;
        if(scrub32==1){
            unsigned pos=lag32>>1;
            unsigned back=1+pos*2;
            unsigned edge=pos<span32-pos?pos:span32-pos;
            if(t>=back)wet=dub31[(t-back)&16383]*4;
            if(edge<48)wet=wet*(int)edge/48;
            if(++lag32>=2*span32)lag32=0;
        }else if(brake32<24576){
            /* Linear slowdown to rest in 557 ms, Q14 history offset. */
            if(!(time31&1))lag32+=brake32*2/3;
            unsigned back=(lag32>>14)+1;
            if(t>back){
                int a=dub31[(t-back)&16383],b=dub31[(t-back-1)&16383];
                wet=4*(a+(((b-a)*(int)(lag32&16383))>>14));
                if(brake32>22000)wet=wet*(24576-(int)brake32)/2576;
            }
            ++brake32;
        }
        last32=wet;if(fade32<256)++fade32;
    }else if(fade32)--fade32;
    if(loop40&&t>=loop40){
        if(repeatMix40<128)++repeatMix40;
        lastLoop40=echo31;
    }else if(repeatMix40)--repeatMix40;
    if(repeatMix40){
        x+=((lastLoop40-x)*(int)repeatMix40)>>7;
        side36=side36*(128-(int)repeatMix40)/128;
    }else if((keys&8)&&!loop40)x+=echo31/2;
    x=colour40(x,t);
    if(fade32)x+=((last32-x)*(int)fade32)>>8;
    if(fade32)side36=side36*(256-(int)fade32)/256;
    if(send)side36=(side36*(100-send)+(wetSide36/2)*send)/100;
    if(send)x=(x*(100-send)+reverb31*send)/100;
    if(amount31){
        int a=1024-amount31;
        int coeff=2+(int)(((unsigned)(a*a)>>10)*a>>9);
        dark31+=(((x-dark31)>>1)*coeff)>>10;
        x=dark31;
        if(a<64)x=x*a/64;
    }else dark31=x;
    if(((keys&32)&&(live_step&1))||(keys&128))x=0;
    if(amount31||((keys&32)&&(live_step&1))||(keys&128))side36=0;
    return x;
}
