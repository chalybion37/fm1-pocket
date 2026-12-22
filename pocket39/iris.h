/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
/* The audio thread publishes three transient envelopes in one word.
 * No trigonometry, drawing or display transfers in the render callback. */
static PocketWord iris_enabled,iris_levels;
static unsigned iris_phase,iris_frames;
static uint32_t iris_time;
static void iris_meter(const unsigned peaks[3],uint32_t master){
    unsigned old=get_word(&iris_levels),levels=0;
    for(unsigned i=0;i<3;i++){
        unsigned prev=(old>>(8*i))&255;
        unsigned v=(peaks[i]*master)>>12;
        unsigned target=(v*255)/(v+((i==2)?290u:950u));
        unsigned tail=prev-((prev+(i==2?31:63))>>(i==2?5:6));
        levels|=(target>tail?target:tail)<<(8*i);
    }
    set_word(&iris_levels,levels);
}
static const int16_t sine_table[256]={0,25,50,75,100,125,150,175,200,224,249,273,297,321,345,369,392,415,438,460,483,505,526,548,569,590,610,630,650,669,688,706,724,742,759,775,792,807,822,837,851,865,878,891,903,915,926,936,946,955,964,972,980,987,993,999,1004,1009,1013,1016,1019,1021,1023,1024,1024,1024,1023,1021,1019,1016,1013,1009,1004,999,993,987,980,972,964,955,946,936,926,915,903,891,878,865,851,837,822,807,792,775,759,742,724,706,688,669,650,630,610,590,569,548,526,505,483,460,438,415,392,369,345,321,297,273,249,224,200,175,150,125,100,75,50,25,0,-25,-50,-75,-100,-125,-150,-175,-200,-224,-249,-273,-297,-321,-345,-369,-392,-415,-438,-460,-483,-505,-526,-548,-569,-590,-610,-630,-650,-669,-688,-706,-724,-742,-759,-775,-792,-807,-822,-837,-851,-865,-878,-891,-903,-915,-926,-936,-946,-955,-964,-972,-980,-987,-993,-999,-1004,-1009,-1013,-1016,-1019,-1021,-1023,-1024,-1024,-1024,-1023,-1021,-1019,-1016,-1013,-1009,-1004,-999,-993,-987,-980,-972,-964,-955,-946,-936,-926,-915,-903,-891,-878,-865,-851,-837,-822,-807,-792,-775,-759,-742,-724,-706,-688,-669,-650,-630,-610,-590,-569,-548,-526,-505,-483,-460,-438,-415,-392,-369,-345,-321,-297,-273,-249,-224,-200,-175,-150,-125,-100,-75,-50,-25};
static int isin(unsigned a){return sine_table[a&255];}
typedef struct {int x,y;} IrisPoint;
static IrisPoint radial(unsigned a,int r){
    IrisPoint p={88+((r*isin(a+64)+512)>>10),88+((r*isin(a)+512)>>10)};
    return p;
}
static void stroke(IrisPoint a,IrisPoint b,int y,uint16_t c){
    if((a.y<y&&b.y<y)||(a.y>=y+44&&b.y>=y+44))return;
    cv_line(a.x,a.y-y,b.x,b.y-y,c);
}
static void circle29(int r,int y,uint16_t color){
    IrisPoint a=radial(0,r);
    for(int t=4;t<=256;t+=4){
        IrisPoint b=radial(t,r);stroke(a,b,y,color);a=b;
    }
}
static void iris_band(int y,int low,int mid,int hi,unsigned angle){
    cv_begin(176,44,BG);
    const uint16_t soft=shade34(12),faint=shade34(6);
    circle29(72,y,soft);
    circle29(67,y,faint);
    for(unsigned i=0;i<64;i++){
        unsigned a=i*4;
        int extra=(hi*(1024+isin(5*a+angle*4)))>>15;
        stroke(radial(a,74),radial(a,75+(i%4==0?5:0)+extra/2),y,i%4==0||extra>5?TEXT:soft);
    }
    int spread=45+(low*19>>8);
    for(unsigned j=0;j<8;j++){
        unsigned a=angle+j*32;
        IrisPoint p=radial(a,spread);
        stroke(p,radial(a+96,spread),y,mid>100?DIM:soft);
        stroke(p,radial(a+32,spread),y,soft);
        cv_rect(p.x-1,p.y-y-1,3,3,TEXT);
    }
    /* Nested polar curves with counter-rotating inner geometry. */
    for(unsigned layer=0;layer<4;layer++){
        IrisPoint prev={0,0};
        for(unsigned a=0;a<=256;a+=2){
            int shape=1024+isin(8*(a-angle)+64+layer*11);
            int radius=11+(shape*(spread-11-(int)layer*5)>>11);
            IrisPoint p=radial(a,radius);
            if(a)stroke(prev,p,y,!layer?TEXT:layer==1?DIM:soft);
            prev=p;
        }
    }
    int core=10+(mid*21>>8);
    for(unsigned i=0;i<8;i++){
        unsigned a=32*i-angle*2;
        stroke(radial(a,core),radial(a+96,core),y,TEXT);
    }
    circle29(4+(low>>5),y,TEXT);
    cv_rect(87,87-y,3,3,TEXT);
    cv_blit(32,32+y);
}
#include "surfaces.h"
static void iris_draw(int full){
    unsigned now=plat_ms(),value=playing?get_word(&iris_levels):0;
    unsigned low=value&255,mid=(value>>8)&255,hi=(value>>16)&255;
    unsigned q=get_word(&pending_style);
    if(full){
        lcd_fill(0,32,32,176,BG);lcd_fill(208,32,32,176,BG);
        cv_begin(240,32,BAR_COLOR);
        cv_text(8,8,&FONT_B,style_labels[get_word(&selected)],TEXT);
        char tempo[4];tempo[0]='0'+song.bpm/100;number2(tempo+1,song.bpm%100);
        cv_text(180,9,&FONT_XS,song.bpm<100?tempo+1:tempo,TEXT);
        cv_text(204,9,&FONT_XS,"BPM",DIM);cv_blit(0,0);
        cv_begin(240,32,BAR_COLOR);
        if(browsing||q){
            cv_text(8,9,&FONT_XS,browsing?family_name[family]:"NEXT BAR",DIM);
            cv_text(104,9,&FONT_XS,browsing?style_labels[order[cursor]]:style_labels[q-1],TEXT);
        }else{
            cv_text(8,2,&FONT_XS,"K1 DESIGN",DIM);
            cv_text(8,16,&FONT_XS,figures[figure],TEXT);
            cv_text(144,2,&FONT_XS,"K2 COLOR",DIM);
            cv_text(144,16,&FONT_XS,ink_names[ink],TEXT);
        }
        cv_blit(0,208);
    }
    if(!full&&(!playing||now-iris_time<48))return;
    iris_time=now;
    iris_phase+=low+mid+hi;
    if(figure<18){
        project29(low,mid,hi,iris_phase);
        for(int y=0;y<176;y+=44)graph29(y);
    }else
    for(int y=0;y<176;y+=44)iris_band(y,low,mid,hi,iris_phase>>7);
    iris_frames++;
}
