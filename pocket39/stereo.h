/* SPDX-License-Identifier: MPL-2.0 */
/* Mid remains the original sum. Side is discarded for the internal speaker.
 * Precompute the per-lane weights once per callback, never in the panel ISR. */
static const uint8_t panorama36[]={50,46,66,50,30,73,35,58};
static volatile uint8_t pan36[8],width36,trim36,listen36;
static volatile int plugged36;
static int weights36[8],wetSide36,side36,sideLP36,sideHP36;
static unsigned fadeIn36;
static int gain36,spread36,limit36;
static void mixDefaults36(void){
    for(unsigned i=0;i<8;i++)pan36[i]=panorama36[i];
    width36=85;trim36=12;listen36=0;
}
static void mixBlock36(void){
    for(unsigned j=0;j<8;j++)weights36[j]=(int)pan36[j]-50;
    /* Q8 levels from -12 through +6 dB, 1 dB steps. */
    static const uint16_t trims[]={64,72,81,91,102,114,128,144,162,181,203,228,256,287,322,362,406,455,511};
    int hp=plugged36==1;
    int want=hp?trims[trim36]:256;
    gain36+=clamp(want-gain36,-6,6);
    int width=hp?width36:0;
    spread36+=clamp(width-spread36,-3,3);
}
static void output36(int32_t *lr,int mid,int master){
    int side=side36*spread36/100;
    int l=mid-side,r=mid+side;
    if(plugged36==1&&listen36){
        l=listen36==3?0:mid;r=listen36==2?0:mid;
    }
    /* +3.52 dB nominal gain. Linked immediate peak ceiling, gradual recovery.
     * Keep products within int32 even for extreme FX stacks. */
    l=(clamp(l,-524288,524287)*(gain36*3))>>9;
    r=(clamp(r,-524288,524287)*(gain36*3))>>9;
    int a=l<0?-l:l,b=r<0?-r:r,peak=a>b?a:b;
    int ceiling=peak>219000?219000*1024/peak:1024;
    if(limit36>ceiling)limit36=ceiling;
    else if(limit36<ceiling&&!(time31&7))limit36++;
    int g=limit36*clamp(master,0,4096)>>10;
    if(fadeIn36<65536){g=g*(int)fadeIn36>>16;fadeIn36++;}
    lr[0]=((l>>2)*g)>>5;lr[1]=((r>>2)*g)>>5;
}
