/* SPDX-License-Identifier: MPL-2.0 */
static const char *option31(unsigned k,char b[4]){
    static const char *const air[]={"NATURAL","RARE","FREQUENT","MANUAL"};
    unsigned v=opts[k],f=form31(get_word(&selected));
    if(k==FORM)return forms31[v];
    if(k==PATH)return f==5&&!opts[FORM]?"DROP ROTATE":f>=2&&f<=5?"FIXED":paths31[f==6?1:f==7?2:0][v];
    if(k==VAR)return variants31[v];
    if(k==MAN)return manual31[v];
    if(k==AIR)return air[v];
    monitor_number(b,k==PACE?pace31[v]:k==MINS?minutes31[v]:k==SPAN?span31[v]:v);
    return b;
}
static void arrangement31(void){
    static const char *const titles[]={"1 SONG","2 GENERATE","3 FLOW","4 GROOVE"};
    static const char *const labels31[]={"1 FORM","2 PATH","3 VARIANT","4 HOLD PART","1 FAMILIARITY","2 EVOLUTION","3 SURPRISE","4 FILLS","1 LOOP BARS","2 DJ MIN","3 SPACE","4 ARP BARS","1 DENSITY","2 CHAOS","3 SWING","4 BREATH"};
    cv_begin(240,38,BAR_COLOR);
    stamp34(8,7,3);
    cv_text(39,4,&FONT_B,titles[editor31],TEXT);
    cv_text(159,6,&FONT_XS,flow_name[flow_mode],TEXT);
    cv_text(39,22,&FONT_XS,style_labels[get_word(&selected)],DIM);
    cv_text(137,22,&FONT_XS,forms31[form31(get_word(&selected))],DIM);
    cv_blit(0,0);
    for(unsigned i=0;i<4;i++){
        char b[4]="   ";unsigned k=editor31*4+i;
        cv_begin(240,39,BG);cv_text(8,11,&FONT_XS,labels31[k],DIM);
        cv_text(110,10,&FONT_B,option31(k,b),TEXT);
        if(k==CHAOS)cv_text(165,12,&FONT_XS,moonLink39?"MOON LOCK":"MANUAL",TEXT);
        slider34(8,32,224,opts[k]*100/limits[k]);
        cv_blit(0,38+i*39);
    }
    cv_begin(240,24,BAR_COLOR);
    cv_text(8,6,&FONT_XS,*status?status:playing?title31:"OCT -/+ PAGE   HOME EXIT",TEXT);cv_blit(0,194);
    cv_begin(240,22,BAR_COLOR);cv_text(8,4,&FONT_XS,editor31==3?(moonLink39?"PRESET- UNLOCK CHAOS":"K2 CHAOS   PRESET+ MOON LOCK"):"EDIT NEXT    SEL RESTART",DIM);cv_blit(0,218);
}
