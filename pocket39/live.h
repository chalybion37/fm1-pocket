/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
/* Family order and browser IDs match Pocket 0.26. The audio thread alone
 * consumes pending selections at the start of a bar during playback. */
static const uint8_t family_first[]={0,8,13,17,21,24,26};
static const uint8_t order[]={0,25,8,9,10,11,17,18,12,13,14,15,16,1,3,4,5,2,6,19,21,22,23,24,20,7};
static const char *const family_name[]={"HIP-HOP","TRAP / DRILL","BREAKS","DUB / DROPS","ORGANIC","ROCK / POLY"};

static unsigned family, cursor;
/* Jam and Reply borrow the full keyboard without changing the Home choice. */
static unsigned layout42(void){
    return (page==GRID||flow_mode==6)?DRUMS42:homeLayout42;
}
static int pads41(void){return layout42()!=FX42;}
static unsigned drumKeys42(unsigned layout){return layout*8;}
static const char *const layoutNames42[]={"27 FX","HYBRID","DRUMS"};
static PocketWord applied41,phrase41;


static unsigned style_origin;
static unsigned engine_id(unsigned i){
    switch(i){case 19:return 1;case 21:return 2;case 22:return 3;case 23:return 4;default:return i+5;}
}
static void follow_style(void){
    unsigned id=get_word(&selected);
    cursor=0;
    while(cursor<25 && order[cursor]!=id)++cursor;
    family=0;
    while(family<5 && cursor>=family_first[family+1])++family;
}
static void recall_panel(unsigned fresh){
    unsigned tag=song.reserved[0], packed=song.reserved[1]&15u;
    ink=(song.reserved[1]>>4)<INKS?song.reserved[1]>>4:0;
    unsigned valid=tag>=128 && tag<154 && packed<15;
    unsigned id=valid?tag-128:23;
    live_page=fresh||valid;
    set_word(&selected,id);
    drop_mode=live_page?engine_id(id):0;
    flow_mode=valid?packed/5:0;
    reply_mode=valid?packed%5:(fresh?ANSWER:0);
    if(fresh)song.bpm=bank[id].bpm;
    set_word(&pending_style,0);
    set_word(&public_bar,0);
    set_word(&public_hats,0);
    browsing=0; energy_control=50;variation=0;motion=0;
    follow_style();
}
static void accept_style(unsigned id){
    set_word(&selected,id);
    drop_mode=engine_id(id);
}
static void toggle_hats33(void){
    if(!take_word(&hats_request)){
        set_word(&record_mode,0);
        set_word(&hats_request,get_word(&public_hats)?2:1);
    }else status="ARP CANCELLED";
    redraw=1;
}
static void live_controls(int32_t *turn,uint32_t pressed,uint32_t note_down){
    if(turn[EN_SELECT])kit31=clamp((int)kit31+turn[EN_SELECT],0,KIT_COUNT-1);
    if(turn[EN_PRESET]){
        cursor=((int)cursor+26+turn[EN_PRESET]%26)%26;
        family=0;while(family<5&&cursor>=family_first[family+1])family++;
        browsing=1;
    }
    if((pressed&(1u<<B_SEL))&&!browsing){
        follow_style();browsing=1;status="BROWSE   SEL CONFIRM";
    }else if((pressed&(1u<<B_SEL))&&browsing){
        unsigned id=order[cursor];
        if(playing){set_word(&pending_style,id==get_word(&selected)?0:id+1);status="";}
        else if(id!=get_word(&selected)){accept_style(id);song.bpm=bank[id].bpm;}
        browsing=0;
    }
    if(turn[EN_K1])song.bpm=clamp(song.bpm+turn[EN_K1],55,190);
    if(turn[EN_K2]){
        if(flow_mode==5)opts[MAN]=clamp(opts[MAN]+turn[EN_K2],0,limits[MAN]);
        else variation=clamp(variation+turn[EN_K2],0,99);
    }
    if(turn[EN_K3]){flow_mode=clamp(flow_mode+turn[EN_K3],0,6);set_word(&reset_plan,1);}
    if(turn[EN_K4]){
        if(pads41())reply_mode=clamp(reply_mode+turn[EN_K4],0,4);
        else opts[DENS]=clamp(opts[DENS]+turn[EN_K4],0,100);
    }
    if(turn[EN_ALGO])energy_control=clamp(energy_control+turn[EN_ALGO],0,100);
    if(playing&&pads41()){
        unsigned hits=0;
        for(unsigned j=0;j<8;j++)if(note_down&(1u<<white[j]))hits|=1u<<j;
        if(layout42()==DRUMS42){
            for(unsigned j=0;j<8;j++)if(note_down&(1u<<white[8+j]))hits|=1u<<(8+j);
        }
        if(hits)add_hits(&taps,hits);

    }
    for(int i=0;i<NE;i++)if(turn[i]){redraw=1;status="";}
    if(turn[EN_SELECT])status=kits31[kit31];
    if(turn[EN_ALGO])status="ALGO   ENERGY";

}
static void live_strip(void){
    cv_begin(240,26,BG);
    for(unsigned i=0;i<16;i++){
        unsigned m=playing?get_word(&columns[i]):0;
        int x=11+13*i+5*(i/4),on=playing&&i==live_step%16;
        int h=6;
        for(;m;m&=m-1)h+=3;
        if(h>20)h=20;
        soft34(x,13-h/2,8,h,on?TEXT:h>6?shade34(20):i%4?ROW:shade34(12));
        if(on)cv_rect(x+2,0,4,2,TEXT);
    }
    cv_blit(0,80);
}
static void live_draw(void){
    unsigned id=get_word(&selected),q=get_word(&pending_style);
    char tempo[4],count[3],v[3],energy[4];
    tempo[0]='0'+song.bpm/100;number2(tempo+1,song.bpm%100);
    number2(v,variation);number2(count,get_word(&public_bar)%100);
    unsigned en=energy_control;
    energy[0]='0'+en/100;number2(energy+1,en%100);
    cv_begin(120,80,BG);
    logo37(10,6,3);

    cv_text(10,40,text_w(&FONT_M,style_labels[id])>109?&FONT_B:&FONT_M,style_labels[id],TEXT);
    cv_text(10,64,&FONT_XS,kits31[kit31],DIM);
    cv_blit(0,0);grove35();
    live_strip();
    cv_begin(240,26,BAR_COLOR);
    if(browsing||q||get_word(&record_mode)||get_word(&public_hats)){
    cv_text(8,7,&FONT_XS,browsing?family_name[family]:q?"NEXT BAR":get_word(&record_mode)?"REC":get_word(&public_hats)?"HATS ONLY":"ENERGY",ACCENT);
    cv_text(106,7,&FONT_XS,browsing?style_labels[order[cursor]]:q?style_labels[q-1]:get_word(&record_mode)?(get_word(&record_mode)==2?"BAR LOOP":"CAPTURING"):get_word(&public_hats)?" ":en==100?energy:energy+1,TEXT);
    }else{
        unsigned a=get_word(&section31);
        char pos[6]="00/00",z[3];number2(z,a&255);pos[0]=z[0];pos[1]=z[1];number2(pos+3,(a>>8)&255);
        
        cv_text(8,5,&FONT_B,playing?title31:forms31[form31(id)],TEXT);
        cv_text(122,8,&FONT_XS,playing?pos:"EDIT SONG",DIM);
        cv_text(185,8,&FONT_XS,"E",DIM);cv_text(199,8,&FONT_XS,en==100?energy:energy+1,TEXT);
    }
    cv_blit(0,106);
    cv_begin(240,40,BG);
    const char *names[]={"1 BPM",flow_mode==5?"2 PART":"2 SEED","3 FLOW",pads41()?"4 REPLY":"4 DENS"};
    char den[4]="100";unsigned d=opts[DENS];number2(den+1,d%100);
    const char *values[]={song.bpm<100?tempo+1:tempo,flow_mode==5?manual31[opts[MAN]]:v,flow_name[flow_mode],pads41()?(reply_mode?labels[reply_mode]:"OFF"):(d==100?den:den+1+(d<10))};
    for(int i=0;i<4;i++){
        int x=31+59*i;
        cv_text(x-text_w(&FONT_XS,names[i])/2,5,&FONT_XS,names[i],DIM);
        const felucca_font_t *f=text_w(&FONT_B,values[i])>56?&FONT_XS:&FONT_B;
        cv_text(x-text_w(f,values[i])/2,21,f,values[i],TEXT);
        if(i)star34(x-30,20,2,shade34(12));
    }
    cv_blit(0,132);
    cv_begin(240,30,BG);
    slider34(10,5,220,en);
    unsigned held=get_word(&keys31);
    if(held)label40(held);
    else if(get_word(&hats_request)||get_word(&public_hats)){
        unsigned req=get_word(&hats_request);
        char left[]="HATS ONLY   0 LEFT   ARP BACK";
        left[12]='0'+get_word(&public_hats);
        soft34(6,11,228,18,TEXT);
        cv_text(10,14,&FONT_XS,req==2?"RETURN NEXT BAR   ARP CANCEL":
            req?(playing?"HATS NEXT BAR   ARP CANCEL":"HATS ARMED   PLAY TO START"):left,BG);
    }
    else if(browsing||q){
        soft34(6,11,228,18,TEXT);
        cv_text(12,14,&FONT_XS,browsing?"PRESS SEL TO LOAD   HOME CANCEL":"QUEUED   BPM STAYS   HOME CANCEL",BG);
    }
    else cv_text(8,14,&FONT_XS,*status?status:!kit_ready?"NO KIT":playing?(flow_mode==5?"K2 HOLD PART    SEQ JAM":get_word(&applied41)!=variation?"NEW SEED NEXT BAR":flow_mode==6?"PLAY 1-8   9-16 SOFT   REPLY":
        homeLayout42==DRUMS42?"1-8 HIT    9-16 SOFT    OCT+ FX":
        homeLayout42==HYBRID42?"1-8 HIT    9-16 FX    OCT- FX":"OCT- DRUMS    OCT+ HYBRID"):"PLAY START    SEQ MANUAL",DIM);
    cv_blit(0,172);
    cv_begin(240,38,BAR_COLOR);
    if(monitor_on){cv_blit(0,202);return;}
    cv_text(10,3,&FONT_XS,playing?"PLAY":"STOP",TEXT);
    cv_text(58,3,&FONT_XS,"BAR",DIM);cv_text(84,3,&FONT_XS,count,TEXT);
    cv_text(124,3,&FONT_XS,overloads?"PEAK":root31?notes31[root31]:"FREE",DIM);
    cv_text(183,3,&FONT_XS,"PKT 043",DIM);
    if(playing){
        char b[5]="0000";unsigned n=get_word(&section31)>>16;
        for(int j=3;j>=0;j--){b[j]='0'+n%10;n/=10;}
        cv_text(10,20,&FONT_XS,flow_mode==2?"DJ ARC":flow_mode==1?"LOOP":flow_mode==5?"HOLD":flow_mode==6?"CALL":forms31[form31(id)],TEXT);
        cv_text(102,20,&FONT_XS,"BAR",DIM);cv_text(130,20,&FONT_XS,b,TEXT);
    }else cv_text(10,20,&FONT_XS,"SELECT KIT    PRESET STYLE",TEXT);
    const char *layout=layoutNames42[layout42()];
    cv_text(230-text_w(&FONT_XS,layout),20,&FONT_XS,layout,TEXT);
    cv_blit(0,202);
}
