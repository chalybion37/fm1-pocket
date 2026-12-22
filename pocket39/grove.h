/* SPDX-License-Identifier: MPL-2.0 */
/* RGB565, 0..32 light. All shades follow the selected ink. */
#define TEXT inks[ink]
static inline uint16_t shade34(unsigned light){
    unsigned c=TEXT;
    return (((c>>11)*light>>5)<<11)|(((((c>>5)&63)*light)>>5)<<5)|((c&31)*light>>5);
}
#define BG 0
#define BAR_COLOR shade34(3)
#define SELECTED shade34(8)
#define ROW shade34(5)
#define DIM shade34(24)
#define ACCENT TEXT
static void star34(int x,int y,int r,uint16_t c){
    cv_rect(x-r,y,2*r+1,1,c);cv_rect(x,y-r,1,2*r+1,c);
    if(r>=4)cv_rect(x-1,y-1,3,3,c);
}
static void soft34(int x,int y,int w,int h,uint16_t c){
    cv_rect(x+3,y,w-6,h,c);cv_rect(x+1,y+1,w-2,h-2,c);cv_rect(x,y+3,w,h-6,c);
}
static void slider34(int x,int y,int w,unsigned v){
    int pos=x+4+(w-9)*v/100;
    cv_rect(x+2,y-1,w-4,3,ROW);cv_rect(x+2,y-1,pos-x-2,3,shade34(18));
    for(int i=1;i<8;i++)cv_rect(x+w*i/8,y-2,1,5,shade34(11));
    soft34(pos-4,y-4,9,9,TEXT);cv_rect(pos-1,y-1,3,3,BG);
}
static void logo37(int x,int y,int scale){
    static const unsigned char g[6][9]={
        {0,0,30,27,27,27,30,24,24},{0,0,14,27,27,27,14,0,0},
        {0,0,15,24,24,24,15,0,0},{24,24,27,30,28,30,27,0,0},
        {0,0,14,27,31,24,15,0,0},{12,12,31,12,12,12,7,0,0}};
    for(int n=0;n<6;n++)for(int j=0;j<9;j++)for(int k=0;k<5;k++)
        if(g[n][j]&(16>>k))cv_rect(x+(n*6+k)*scale,y+j*scale,scale,scale,j<6?TEXT:DIM);
}
/* Both sizes share a rounded, translucent cap and curved stem. */
static void blue38(int root,int base,int s,int small,unsigned t){
    int look=(small? -1:1)*(s==2?1:-1);
    unsigned phase=t*(small?8u:6u)+(small?211u:0u);
    int sway=(isin(phase)*3+isin(phase*2+27)/2)*s/1024;
    int x=root+look*s+sway;
    int lift=(isin(phase*2-53)+1024)*s/940;
    int height=small?12:14,stem=small?13:16;
    int rim=base-stem*s-lift;
    /* Local blue halo, clipped to the active LCD strip. */
    int radius=(small?19:22)*s;
    int cy=rim-height*s/3;
    int pulse=(isin(5*t+small*121)+1024)/160;
    for(int j=-radius;j<=radius;j+=2){
        if(cy+j+1<0||cy+j>=(int)cv_h)continue;
        for(int i=-radius;i<=radius;i+=2){
            int q=radius*radius-i*i-j*j;
            if(q<=0)continue;
            int b=q*(66+pulse)/(radius*radius);
            int power=(b*b)>>6;
            for(int row=cy+j;row<cy+j+2;row++){
                if(row<0||row>=(int)cv_h)continue;
                for(int col=x+i;col<x+i+2;col++){
                    if(col<0||col>=(int)cv_w)continue;
                    uint16_t *dst=cv_px+row*cv_w+col;
                    unsigned old=swap16(*dst);
                    int g=((old>>5)&63)+(power>>2),blue=(old&31)+(power>>2);
                    *dst=swap16((old&0xf800)|((g>63?63:g)<<5)|(blue>31?31:blue));
                }
            }
        }
    }
    /* Gill fan behind the stalk. The two outer contours roll under,
       while the centre of the lip lifts to reveal the attachment. */
    int w=small?13:15;
    int tilt=look*21+isin(phase-24)/18;
    for(int i=-w+1;i<w;i++){
        int d=i<0?-i:i;
        int depth=(w*w-i*i)*s*4/(w*w);
        int y=rim+(i*s*tilt)/1024-2*s;
        uint16_t violet=RGB(71,29,128);
        cv_rect(x+i*s,y,s,depth,violet);
        if(d%3==1&&depth>s){
            cv_rect(x+i*s,y,s,depth-s,RGB(173,107,247));
            cv_rect(x+i*s-(i<0?-1:1)*s,y,s,s,RGB(124,65,213));
        }
    }
    /* Shared half-profile, sampled from the crown to the rolled edge. */
    static const int8_t dome[]={14,14,14,13,13,12,11,10,10,9,9,8,8,7,6,3};
    static const int8_t edge[]={-2,-2,-2,-2,-2,-2,-2,-1,-1,-1,-1,0,0,0,0,-1};
    for(int i=-w;i<=w;i++){
        int d=i<0?-i:i;
        int u=small?(15*d+6)/13:d;
        int h=(dome[u]*height+7)/14;
        int skew=(i*s*tilt)/1024;
        int lip=rim+edge[u]*s+skew;
        int top=rim-h*s+skew;
        int px=x+i*s,depth=lip-top;
        int light=(15-u)*3+pulse;
        cv_rect(px,top,s,depth,RGB(8,85+light,208));
        cv_rect(px,top,s,(depth*3+2*s)/4,RGB(0,151+light,250));
        cv_rect(px,top,s,(depth+(i<0?2*s:0))/2,RGB(9,209+light/2,255));
        if(depth>=5*s && d>=4 && d%3==1)
            cv_rect(px,lip-3*s,s,2*s,RGB(12,177+light,248));
        cv_rect(px,top,s,s+(i<0&&d<w-2?s:0),RGB(147,250,255));
        cv_rect(px,lip-s,s,s,RGB(75,245,255));
    }
    /* The neck reaches into the dome. Nothing on the underside
       is drawn over the stem or the face. */
    int neck=rim-2*s;
    int face=rim;
    int cheek=x;
    /* Round the attachment over the lip. The central stem continues
       into the cap while the gills remain visible to either side. */
    static const uint8_t rise[]={4,4,4,4,3,3,2};
    for(int i=-6;i<=6;i++){
        int d=i<0?-i:i;
        int join=neck-rise[d]*s+(i*s*tilt)/1024;
        uint16_t shade=d==6?RGB(24,85,144):d==5?RGB(65,162,222):
                       i==-4?RGB(211,251,255):RGB(155,216,255);
        cv_rect(x+i*s,join,s,neck-join,shade);
        if(d<5)cv_rect(x+i*s,join,s,s,RGB(115,192,245));
    }
    for(int k=0;k<=base-neck;k++){
        int u=k*256/(base-neck);
        int bend=isin(u/2)*look*s/950;
        int cx=k<2*s?x:root+((x-root)*(256-u))/256+bend;
        int y=neck+k;
        const int half=6; /* Both stems stay 13 pixels wide through the bend. */
        int a=cx-half*s;
        int lit=isin(u/2)/32;
        cv_rect(a,y,(2*half+1)*s,1,RGB(24,85,144));
        cv_rect(a+s,y,(2*half-1)*s,1,RGB(65,162+lit,222));
        cv_rect(a+2*s,y,(2*half-3)*s,1,RGB(155+lit,216+lit,255));
        cv_rect(a+2*s,y,s,1,RGB(211,251,255));
        if(y==face+s)cheek=cx;
    }
    /* Relaxed lids and a short, gently curved smile. */
    int blink=small?t%53==17:t%47==8;
    int fx=cheek;
    uint16_t dark=RGB(7,16,61);
    for(int i=-1;i<=1;i+=2){
        int eye=fx+i*3*s;
        cv_rect(eye-s,face+s,s,s,dark);
        cv_rect(eye+s,face+s,s,s,dark);
        cv_rect(eye,face+blink*s,s,s,dark);
        cv_rect(fx+i*4*s,face+3*s,s,s,RGB(192,166,238));
    }
    cv_rect(fx-s,face+4*s,3*s,s,RGB(45,56,117));
    cv_rect(fx-2*s,face+3*s,s,s,RGB(98,123,184));
    cv_rect(fx+2*s,face+3*s,s,s,RGB(98,123,184));
}
static void grove35(void){
    last35=plat_ms();
    unsigned t=last35/125;
    cv_begin(120,80,BG);
    for(int j=0;j<70;j+=2){
        int edge=10-j/8;
        cv_rect(edge,j,120-edge,2,RGB(6+j/3,5+j/3,20+j*3/4));
    }
    for(unsigned i=0;i<35;i++){
        int x=10+(i*43+110-(t/(2+i%5))%110)%110,y=3+((i*733+19*i*i+51)%131)%39;
        int light=(isin(t*(3+i%5)+i*47)+1024)/12;
        uint16_t c=RGB(72+light,70+light,85+light);
        if(i%6==0)star34(x,y,1+light/50,c);else cv_rect(x,y,1+(light>146),1+(light>146),c);
    }
    moon35(29,17,12);
    for(int i=0;i<19;i++){
        int x=12+i*6,h=8+(i*13)%25;
        for(int j=0;j<h;j+=2){
            int w=j/4+1;cv_rect(x-w,66-h+j,2*w,2,RGB(24,51+i%3*5,72));
        }
    }
    for(int i=0;i<6;i++){
        int x=25+i*18,h=13+(i*17)%27;
        for(int j=0;j<h;j+=2){
            int w=j/5+1+(j%10)/3;cv_rect(x-w,70-h+j,2*w,2,RGB(17,88+i%4*8,91));
        }
    }
    for(int x=0;x<120;x+=2){
        int y=69+((x/8)%5);
        cv_rect(x,y,2,78-y,RGB(13,52,49));
        if(x%6==0)cv_rect(x,y-(x%5),2,2+x%5,RGB(110,202,114));
    }
    blue38(81,72,1,0,t);
    blue38(44,74,1,1,t);
    for(int i=0;i<5;i++){
        int x=15+i*23+isin(t*3+49*i)/220,y=52+i%3*6+isin(t*4+65*i)/160;
        if(i!=2&&i!=3)cv_rect(x,y,2,2,RGB(230,255,121));
    }
    cv_blit(120,0);
}
/* Small panel stamps: envelope, echo, beat, new growth, tape. */
static void stamp34(int x,int y,unsigned icon){
    static const uint16_t stamps[][12]={
        {0x100,0x180,0x180,0x2c0,0x240,0x660,0x430,0xc1c,0x807,0,0xfff,0},
        {0,0x060,0x090,0x198,0x398,0x318,0x618,0x618,0x318,0x198,0x090,0x060},
        {0,0x018,0x018,0x198,0x19b,0xd9b,0xd9b,0x19b,0x198,0x018,0x018,0},
        {0,0x00f,0x01e,0xf3c,0x798,0x390,0x110,0x0a0,0x060,0x060,0x060,0x1f8},
        {0,0x7fe,0xfff,0xc03,0xd9b,0xd9b,0xc03,0xfff,0xe07,0xc03,0x7fe,0}
    };
    for(unsigned j=0;j<12;j++)for(unsigned i=0;i<12;i++)
        if(stamps[icon][j]&(2048>>i))cv_rect(x+i*2,y+j*2,2,2,j<7?TEXT:DIM);
}
