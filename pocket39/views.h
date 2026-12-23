/* SPDX-License-Identifier: MPL-2.0 */
static void stage_draw(unsigned full){
    unsigned r=get_word(&record_mode);
    int mix=page==FILTER&&subpage31==2;
    static const char *const audition[]={"STEREO","MONO","LEFT ONLY","RIGHT ONLY"};
    if(full){
        cv_begin(240,40,BAR_COLOR);
        stamp34(8,7,page==SHAPE?0:page==FILTER?1:2);
        cv_text(39,4,&FONT_B,page==GRID?"JAM":mix?"MIXER":page==FILTER?(subpage31?"DYNAMICS":"MASTER FX"):(subpage31?"ENVELOPE":"DRUM ENV"),TEXT);
        cv_text(page==GRID?111:139,6,&FONT_XS,page==GRID?kits31[kit31]:mix?(plugged36==1?audition[listen36]:"SPEAKER"):page==SHAPE?track_names[voice]:style_labels[get_word(&selected)],TEXT);
        cv_text(39,22,&FONT_XS,mix?"3/3   PRESET TEST   HOME EXIT":page==SHAPE?(subpage31?"2/2   ENV MIX     HOME EXIT":"1/2   ENV ADSR    HOME EXIT"):page==FILTER?(subpage31?"2/3    FX MIXER    HOME EXIT":"1/3    FX ROOM    HOME EXIT"):r==2?"REC LOOP   REC RELEASE":r?"CAPTURING BAR":"1-8 HIT   9-16 SOFT",DIM);
        cv_blit(0,0);
    }
    if(page==GRID){
        for(unsigned i=0;i<8;i++){
            cv_begin(240,20,BG);
            cv_text(6,4,&FONT_XS,track_names[i],TEXT);
            for(unsigned k=0;k<16;k++){
                int hit=(get_word(&columns[k])>>i)&1;
                soft34(grid_x(k),3,8,14,hit?TEXT:(k/4)%2?ROW:SELECTED);
                if(playing&&live_step%16==k)cv_rect(grid_x(k),9,8,2,hit?BG:TEXT);
            }
            cv_blit(0,40+i*20);
        }
    }else if(full){
        static const char *const f[]={"1 LOW PASS","2 HIGH PASS","3 CLIP","4 WET","1 COMP","2 GAIN","3 VERB MIX","4 DECAY"};
        static const char *const e[]={"1 SOUND","2 LEVEL","3 ATTACK","4 TAIL","1 DECAY","2 SUSTAIN","3 RELEASE","4 GATE"};
        for(unsigned i=0;i<4;i++){
            unsigned k=i+4*subpage31;unsigned v=mix?(i==0?(voice+1)*100/8:i==1?pan36[voice]:i==2?width36:trim36*100/18):page==FILTER?fx31[k]:subpage31?env31[voice][3+i]:i?env31[voice][i-1]:(voice+1)*100/8;
            char b[4]="   ";monitor_number(b,v);
            static const char *const stereo[]={"1 SOUND","2 PAN","3 WIDTH","4 HP DB"};
            if(mix&&(i==1||i==3)){
                int a=i==1?(int)pan36[voice]-50:(int)trim36-12;
                monitor_number(b,a<0?-a:a);
                b[0]=!a?' ':i==1?(a<0?'L':'R'):(a<0?'-':'+');
                if(i==1&&!a)b[0]='C';
            }
            cv_begin(240,40,BG);
            cv_text(9,6,&FONT_B,mix?stereo[i]:page==FILTER?f[k]:e[k],DIM);
            cv_text(159,6,&FONT_B,((page==SHAPE&&!k)||(mix&&!i))?track_names[voice]:b,TEXT);
            slider34(9,30,222,v);
            cv_blit(0,40+40*i);
        }
    }
    if(full){
        cv_begin(240,40,BAR_COLOR);
        if(page==GRID){
            unsigned state=get_word(&phrase41);
            cv_text(8,5,&FONT_XS,"K4 REPLY",DIM);
            cv_text(75,5,&FONT_XS,reply_mode?labels[reply_mode]:"OFF",TEXT);
            cv_text(143,5,&FONT_XS,!playing?"STOPPED":r==2?"REC LOOP":!reply_mode?"PLAY FREE":state==1?"CALL IN":state==2?"REPLYING":"LISTENING",TEXT);
            cv_text(8,21,&FONT_XS,flow_name[flow_mode],TEXT);
            cv_text(76,21,&FONT_XS,"SEQ / HOME   EXIT",DIM);
        }else{
        cv_text(8,5,&FONT_XS,playing?"PLAYING":"STOPPED",TEXT);
        cv_text(82,5,&FONT_XS,*status?status:"HOME RETURN",DIM);
        cv_text(8,21,&FONT_XS,"SEL RESET    SAVE STOPPED",DIM);
        }
        cv_blit(0,200);
    }
}
static void calendar35(void){
    static const char *const phases[]={"NEW MOON","WAXING CRESCENT","FIRST QUARTER","WAXING GIBBOUS","FULL MOON","WANING GIBBOUS","LAST QUARTER","WANING CRESCENT"};
    const char *name=phases[((phase35+2250000)/4500000)%8];
    char val[4][5]={"2000","00","00","00"},lit[]="000% LIT";
    number2(val[0]+2,year35%100);number2(val[1],month35);number2(val[2],day35);number2(val[3],hour35);
    monitor_number(lit,pct35);
    cv_begin(240,40,BAR_COLOR);cv_text(10,10,&FONT_B,"MOON CALENDAR",TEXT);cv_text(153,11,&FONT_XS,"GLO SLOTS",DIM);cv_blit(0,0);
    cv_begin(240,40,BG);moon35(120,20,18);
    star34(70,14,4,DIM);star34(182,26,3,TEXT);star34(166,9,2,DIM);cv_blit(0,40);
    cv_begin(240,40,BG);cv_text(120-text_w(&FONT_B,name)/2,2,&FONT_B,name,TEXT);
    cv_text(120-text_w(&FONT_XS,lit)/2,23,&FONT_XS,lit,DIM);cv_blit(0,80);
    static const char *const names[]={"1 YEAR","2 MONTH","3 DAY","4 UTC H"};
    cv_begin(240,40,BAR_COLOR);
    for(int i=0;i<4;i++){
        cv_text(30+60*i-text_w(&FONT_XS,names[i])/2,3,&FONT_XS,names[i],DIM);
        cv_text(30+60*i-text_w(&FONT_B,val[i])/2,18,&FONT_B,val[i],TEXT);
    }
    cv_blit(0,120);
    cv_begin(240,40,BG);cv_text(10,6,&FONT_XS,moonLink39?"CHAOS LOCK":"CHAOS FREE",DIM);
    char c39[5]="   %";monitor_number(c39,opts[CHAOS]);cv_text(100,6,&FONT_XS,c39,TEXT);
    cv_text(148,6,&FONT_XS,"USB TIME IN",DIM);
    cv_text(10,22,&FONT_XS,"HOME APPLY    GLO SLOTS",DIM);cv_blit(0,160);
    cv_begin(240,40,BAR_COLOR);cv_text(10,10,&FONT_XS,*status?status:playing?"STOP TO SAVE":"SAVE OVERWRITES SONG",TEXT);
    char label[]="SLOT 1";label[5]+=slot;cv_text(184,10,&FONT_XS,label,DIM);cv_blit(0,200);
}
