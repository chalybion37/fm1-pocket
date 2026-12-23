/* SPDX-License-Identifier: MPL-2.0 */
/* One atomic panel snapshot. Bits 0..10 are the original black keys.
 * Bits 11..26 are the white performance row in physical order. */
enum { FX42, HYBRID42, DRUMS42, LAYOUTS42 };
static unsigned homeLayout42,blocked40;
static const char *const padName40[]={
    "MUFFLE","THIN","DRIVE","DUB","WASH","CHOP","REPEAT","CUT","REVERSE","TAPE STOP","ROLL",
    "LOOP 8","LOOP 16T","LOOP 32","LOOP 64",
    "KICK 8","CLAP 16","HAT 32","TOM RUN",
    "NO KICK","NO SNARE","TOPS","KICK SOLO",
    "CRUSH","FLANGE","LOW PASS","PUMP"
};
static void label40(unsigned mask){
    int x=8;
    for(int j=26;j>=0;--j)if(mask&(1u<<j)){
        int width=text_w(&FONT_XS,padName40[j]);
        if(x+width>220){cv_text(x,14,&FONT_XS,"+",TEXT);break;}
        cv_text(x,14,&FONT_XS,padName40[j],j>=11?TEXT:DIM);
        x+=width+10;
    }
}
static unsigned white40,repeatMix40,loop40,muted40;
static int ramp40[3];
static int lastLoop40,lane40[8],dust40,lp40,flange40,pump40;
static void reset40(void){
    for(int i=0;i<8;i++)lane40[i]=128;
    repeatMix40=loop40=muted40=0;
    ramp40[0]=ramp40[1]=ramp40[2]=0;
    dust40=lp40=flange40=0;pump40=256;
}
static void padsBlock40(unsigned keys,unsigned sixteenth){
    white40=keys>>11;
    /* One repeat head, shortest held division wins. */
    loop40=white40&8?sixteenth/4:white40&4?sixteenth/2:
        white40&2?sixteenth*2/3:keys&64?sixteenth:white40&1?sixteenth*2:0;
    if(loop40>16383)loop40=16383;
    muted40=(white40&256?1:0)|(white40&512?10:0)|
             (white40&1024?139:0)|(white40&2048?254:0);
}
static inline int laneLevel40(unsigned j,int v){
    int target=(muted40&(1u<<j))?0:128;
    if(lane40[j]!=target)lane40[j]+=target?1:-1;
    return lane40[j]==128?v:(v*lane40[j])>>7;
}
/* Post-repeat colour. Short moving tap shares the half-rate dub buffer.
 * The beat envelope follows the real step boundaries, including swing. */
static inline int colour40(int x,unsigned t){
    if((white40&0x7000)||ramp40[0]||ramp40[1]||ramp40[2]){
        for(unsigned i=0;i<3;i++){
            int target=(white40&(4096u<<i))?128:0;
            if(ramp40[i]!=target)ramp40[i]+=target?1:-1;
        }
        if(ramp40[0]){
            if(!(time31&7))dust40=(x/512)*512;
            x+=((dust40-x)*ramp40[0])>>7;
            side36=side36*(128-ramp40[0])>>7;
        }else dust40=x;
        if(ramp40[1]){
            unsigned ph=(time31>>8)&255;
            unsigned lag=8+(ph>127?255-ph:ph);
            flange40=t>=lag?dub31[(t-lag)&16383]*4:0;
            int mix=ramp40[1]*2/5;
            x+=((flange40-x)*mix)>>7;
            side36=side36*(128-mix)>>7;
        }
        if(ramp40[2]){
            lp40+=(x-lp40)>>4;
            x+=((lp40-x)*ramp40[2])>>7;
            side36=side36*(128-ramp40[2])>>7;
        }else lp40=x;
    }else dust40=lp40=x;
    if((white40&32768)||pump40!=256){
        int target=256;
        if(white40&32768){
            unsigned beat=live_step&3;
            target=beat==0?38:beat==1?116:beat==2?201:256;
        }
        if(pump40!=target)pump40+=pump40<target?1:-1;
        x=x*pump40/256;side36=side36*pump40/256;
    }
    return x;
}
