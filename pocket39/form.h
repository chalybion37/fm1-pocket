/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
enum {FORM,PATH,VAR,MAN,FAM,EVO,SUR,FILL,PACE,MINS,AIR,SPAN,DENS,CHAOS,SWING,BREATH,NP};
static const uint8_t limits[NP]={7,12,8,7,100,100,100,100,3,4,3,2,100,100,32,100};
static const uint8_t defaults31[NP]={0,0,0,1,70,65,35,55,0,0,0,0,50,0,0,85};
static volatile uint8_t opts[NP];
static unsigned moonLink39;
static void followMoon39(void){
    if(moonLink39)opts[CHAOS]=(uint8_t)pct35;
}
static const char *const flow_name[]={"AUTO","LOOP","DJ SET","SONG","INFINITE","MANUAL","REPLY"};
static const char *const forms31[]={"BY STYLE","GENERATE 32","CLASSIC 16","DANCE 128","HIP HOP 72","US DROP 24","ORGANIC 16","RIDDIM 16"};
static const char *const paths31[3][13]={
 {"ROTATE","SLOW REVEAL","HOOK FIRST","TRADE PHRASES","FAKEOUT","BEAT SWITCH","REPRISE","BACK PORCH","SLOW BURN","CUTAWAY","AFTER HOURS","TIDE","TURNAROUND"},
 {"ROTATE","GERMINATION","BLOOM","CANOPY","DECAY","REBIRTH","MIGRATION","FIRST LIGHT","ROOTS","AFTER RAIN","WILDFLOWER","NIGHTFALL","CLEARING"},
 {"ROTATE","DOUBLE DROP","SWITCHBACK","TRADE TWOS","NEGATIVE SPACE","FALSE START","RELOAD","OFFSET","SUSPEND","ECHO","REWIND","HALF STEP","SECOND WIND"}};
static const char *const variants31[]={"AUTO","ORIGINAL","SYNCOPATE","KICK SWAP","PERCUSSION","DOUBLE TIME","HALF TIME","MINIMAL","PEAK"};
static const char *const manual31[]={"INTRO","VERSE A","BUILD","DROP A","BREAK","HOOK","BRIDGE","OUTRO"};
static const char *const vocab31[5][4]={
 {"VERSE A","VERSE B","HOOK","BRIDGE"},{"PULSE","LIFT","PEAK","BREAK"},{"DROP A","DROP B","IMPACT","BREAK"},
 {"ROLL","CHOP","DOUBLE","HALF"},{"HOME","ANSWER","BLOOM","SPACE"}};
static const char *const arcs31[2][8]={{"HOME","LIFT","PUSH","EASE","SPACE","LIFT","PUSH","HOME"},{"OPEN","LIFT","DRIVE","RESET","LIFT","SPACE","PEAK","LAND"}};
static const char map31[12][9]={"00111245","11222455","12132415","22411330","11330255","11442425","01142135","11134225","03112415","01424225","22431105","11433125"};
static const char cut31[12][9]={"UAAABXBB","AABBAAXB","ABABXUAB","XAAXBBAB","UABXABBB","AAAXUBBA","UABAXABB","AAUXXUBB","ABAXABAX","UBBXAABA","AXAABXBB","AAXBUABB"};
static const uint8_t pace31[]={32,8,16,64},minutes31[]={60,15,30,90,120},span31[]={2,1,4};
static const uint8_t length31[]={32,32,16,128,72,24,16,16};
static const char classic31[4][9]={"ABXUR","IUAXUBO","IAHBHXRO","UAXUB"};
static const uint8_t counts31[4][8]={{4,4,2,2,4},{16,8,32,16,8,32,16},{4,16,8,16,8,8,8,4},{4,8,2,2,8}};
static const char *const classicNames[4][8]={
 {"A","B","BREAK","BUILD","RETURN"},
 {"INTRO","BUILD","DROP A","BREAK","BUILD","DROP B","OUTRO"},
 {"INTRO","VERSE A","HOOK","VERSE B","HOOK","BRIDGE","FINAL HOOK","OUTRO"},
 {"BUILD","DROP A","BREAK","BUILD","DROP B"}};
static unsigned form31(unsigned id){
    if(opts[FORM])return opts[FORM];
    return id==19?5:id==21?7:(id==22||id==23)?6:1;
}
typedef struct {unsigned mode,form,path,pos,len,local,n,variant,remember,section;char code;const char *name;} Scene31;
static Scene31 scene31;
static uint8_t memory31[4][16][8],valid31;
static PocketWord reset_plan,finished31,section31;
static const char *volatile title31;
static unsigned editor31,period31;
static void publish31(void){
    title31=scene31.name;
    set_word(&section31,(scene31.local+1)|(scene31.n<<8)|((scene31.pos+1)<<16));
}
static int plan31(unsigned id,unsigned bar,unsigned seed){
    Scene31 *q=&scene31;
    unsigned f=form31(id),mode=flow_mode;
    *q=(Scene31){.mode=mode,.form=f,.len=length31[f],.variant=opts[VAR],.code='A',.name="GROOVE",.n=8};
    if(!bar){valid31=0;arc_len=0;}
    if(mode==3&&bar>=q->len)return 0;
    unsigned pos=bar%q->len,round=bar/q->len,family=bank[id].family;
    q->pos=pos;
    arc_energy=50;
    if(mode==1||mode==2){
        unsigned dj=mode==2;
        if(!arc_len||bar-arc_start>=arc_len){
            arc_start=bar;
            arc_len=dj?32*((minutes31[opts[MINS]]*song.bpm+64)/128):pace31[opts[PACE]];
            if(!arc_len)arc_len=32;
        }
        unsigned t=bar-arc_start;
        arc_energy=wave_level(t,arc_len,salt32(seed+arc_start),dj);
        arc_energy=clamp(50+((int)arc_energy-50)*opts[BREATH]/85,0,100);
        unsigned e=clamp((int)arc_energy+energy_control-50,0,100);
        q->name=arcs31[dj][8*t/arc_len];q->pos=t;q->len=arc_len;
        q->local=t%8;q->code=e<34?'X':e>=68?'H':e>=54&&(t/8)%2?'B':'A';
    }else if(mode==5||mode==6){
        q->name=mode==6?"REPLY ONLY":manual31[opts[MAN]];
        q->code="IAUAXHXO"[opts[MAN]];q->local=bar%8;
    }else if(f==1){
        unsigned salt=salt32(seed+id*173u),i=pos/4;
        q->path=opts[PATH]?opts[PATH]-1u:(salt%12+(round%12)*5)%12;
        const char *code=plans[q->path];q->code=code[i];q->n=4;q->local=pos%4;
        unsigned dice=salt32(salt+round*431+i*97),accent=0;
        if(i&&i<7&&dice%100<opts[SUR]&&q->code!='X'&&q->code!='U'){
            q->n=2;q->local=pos%2;
            if(pos%4>=2){accent=13;q->code=code[i+1]=='H'?'U':dice&256?'X':'B';}
        }
        char c=q->code;
        q->name=c=='I'?"INTRO":c=='R'?"RETURN":c=='U'?"BUILD":vocab31[family][c=='A'?0:c=='B'?1:c=='H'?2:3];
        unsigned chance=salt32(salt+round*241+i*47+accent);
        static const uint8_t variants[5][3]={{2,3,4},{2,4,8},{3,4,8},{2,5,8},{2,4,3}};
        if(!q->variant&&(c=='B'||c=='H')&&chance%100<opts[EVO])q->variant=variants[family][(chance>>8)%3];
        q->remember=!opts[VAR]&&(c=='R'||(c=='A'&&i))&&chance%100<opts[FAM];
    }else if(f>=6){
        q->path=opts[PATH]?opts[PATH]-1u:((seed+id*3)%12+(round%12)*5)%12;
        const char *plan=f==6?map31[q->path]:cut31[q->path];
        char codes[8];memcpy(codes,plan,8);
        unsigned h=salt32(id*191+seed*71+round*983);
        if(h%100<opts[SUR]){
            unsigned k=2+(h>>9)%4;
            codes[k]=f==6?(plan[k]=='3'?'4':'3'):(plan[k]=='X'?'U':'X');
        }
        unsigned i=pos/2,start=i,end=i;
        while(start&&codes[start-1]==codes[i])start--;
        while(end<7&&codes[end+1]==codes[i])end++;
        q->local=pos-2*start;q->n=2*(end-start+1);
        char token=codes[i];
        if(f==6){
            static const char *const names[]={"INTRO","HOME","BLOOM","SPACE","ANSWER","RETURN"};
            q->name=names[token-'0'];q->code="IAHXBR"[token-'0'];
        }else{
            q->code=token;q->name=token=='U'?"BUILD":token=='X'?"BREAK":token=='B'?"ANSWER":"STOMP";
        }
        unsigned choice=salt32(h+start*71);
        if(!opts[VAR]&&(q->code=='H'||q->code=='B')&&choice%100<opts[EVO]){
            static const unsigned changes[2][4]={{2,4,7,3},{2,4,6,8}};
            q->variant=changes[f-6][(choice>>10)%4];
        }
        q->remember=!opts[VAR]&&(q->code=='R'||(q->code=='A'&&start))&&choice%100<opts[FAM];
        if(!opts[VAR]&&mode!=3){
            int energy=wave_level(bar%128,128,salt32(seed+id+bar/128),0);
            arc_energy=clamp(50+(energy-50)*opts[BREATH]/110,0,100);
        }
    }else{
        if(f==5&&!opts[FORM]){
            static const char patterns[6][7]={"UAXUBR","IAXBUR","AXUBXR","UIABXR","IUXABR","UBXUAR"};
            static const uint8_t lens[6][6]={{4,8,2,2,6,2},{2,6,2,8,2,4},{6,2,4,8,2,2},{2,2,8,6,2,4},{2,4,2,6,8,2},{4,6,4,2,6,2}};
            unsigned j=(seed+round)%6,k=0;q->path=j;
            while(k<5&&pos>=lens[j][k]){pos-=lens[j][k];k++;}
            q->local=pos;q->n=lens[j][k];q->code=patterns[j][k];
            q->name=q->code=='I'?"INTRO":q->code=='U'?"BUILD":q->code=='A'?"DROP A":q->code=='B'?"DROP B":q->code=='R'?"RETURN":"BREAK";
            publish31();return 1;
        }
        unsigned i=0;
        while(i<7&&pos>=counts31[f-2][i]){pos-=counts31[f-2][i];i++;}
        q->n=counts31[f-2][i];q->local=pos;q->code=classic31[f-2][i];q->name=classicNames[f-2][i];
    }
    publish31();return 1;
}
static unsigned air31(unsigned bar,unsigned energy,unsigned seed){
    static const unsigned spans[]={16,32,8,16};
    unsigned mode=opts[AIR],span=spans[mode];
    if(!bar||mode==3||scene31.mode>=5||scene31.code=='U'||scene31.code=='O'||get_word(&record_mode))return 0;
    unsigned dice=salt32(seed+bar/span*73),n=energy<43||((dice>>8)%4==0&&energy<68)?2:1;
    if(scene31.mode==3&&bar+n>=scene31.len)return 0;
    return bar%span==span-n&&dice%100<(energy<43?95:energy>=68?32:76)?n:0;
}
static void shape31(unsigned bar,unsigned s,unsigned seed,uint8_t v[8]){
    Scene31 *q=&scene31;
    unsigned n=q->local%4,r=salt32(seed+bar*971+s*109),variant=q->variant;
    char c=q->code;
    if(q->mode==6){memset(v,0,8);return;}
    if((q->form==1||q->form>=6)&&q->mode!=1&&q->mode!=2&&q->mode!=5){
        if(c=='A'&&!(valid31&(1u<<n))){memcpy(memory31[n][s],v,8);if(s==15)valid31|=1u<<n;}
        if(q->remember&&valid31)memcpy(v,memory31[valid31&(1u<<n)?n:0][s],8);
    }
    if(c=='I'||c=='X'||c=='O'){
        if(s&&(c!='I'||q->local<q->n/2))v[0]=0;
        if(s%4!=2)v[2]=0;
        v[1]=v[5]=v[6]=v[7]=0;
        if(c=='O'&&q->local+1==q->n&&s>=8)memset(v,0,8);
    }
    if(c=='H'&&!q->local&&!s)v[6]=111;
    if(c=='B'&&q->local%2&&s==7)v[4]=78;
    if(c=='U'){
        int last=q->local+1==q->n;
        if(s%(last?2:4)==0)v[3]=clamp(40+3*s+q->local*6,40,124);
        if(last&&s>=12){memset(v,0,8);return;}
    }
    if(variant==2&&s%4==3)v[5]=76;
    if(variant==3&&s)v[0]=s==7||s==11?110:0;
    if(variant==4&&s%4==1)v[4+s%3]=87;
    if(variant==5){v[2]=s%2?71:107;if(s%4==2)v[3]=93;}
    if(variant==6){v[1]=0;v[3]=s==8?126:0;if(s%2)v[2]=0;}
    if(variant==7)v[1]=v[4]=v[5]=v[6]=v[7]=0;
    if(variant==8){if(s%2)v[2]=93;if(s==14)v[0]=115;}
    if(variant!=1&&variant!=7&&c!='X'&&c!='I'&&c!='O'&&c!='U'){
        if(s>=13&&q->local+1==q->n&&salt32(seed+bar)%100<opts[FILL])v[s==13?3:s==14?7:4]=66+5*(s-13);
        if(s%2&&r%100<opts[CHAOS]*22/100)v[4+(r>>8)%3]=65;
        if(opts[DENS]>50&&r%100<(opts[DENS]-50u)*3/2&&!v[2])v[2]=67;
    }
    if(opts[DENS]<50)for(unsigned i=1;i<8;i++)if(i!=3&&(r+i*37)%100<(50u-opts[DENS])*2)v[i]=0;
}
