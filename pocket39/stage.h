/* SPDX-License-Identifier: MPL-2.0 */
enum {MAIN, GRID, FILTER, SHAPE, ARRANGE};
static unsigned page,voice,figure;
static PocketWord columns[16],record_mode;
#include "form.h"
static uint8_t recorded[16][8];
static unsigned cur_column,mask31;
static volatile uint8_t fx31[8],env31[8][7];
static int lp31,hp31;
static PocketWord keys31;
static unsigned subpage31,pitch31;
#include "performance.h"
static unsigned age31[8],amp31[8];
static uint8_t saved_flow,saved_reply,saved_energy;
typedef struct {
    Song data;
    uint8_t id,live,flow,reply,energy,seed,ink,fx[8],env[8][7],pattern,bar,motion,skyHour;
} Session;
/* skyHour uses 0.34 tail padding. Date occupies two legacy Song panel bytes,
 * superseded by explicit live, ink, flow, reply and style fields. */
_Static_assert(sizeof(Session)==sizeof(Song)+76,"keep legacy slot offsets");
typedef struct {uint32_t sig,revision; Session s; uint8_t root,snare,kit,pad,settings[NP],pan[8],width,trim,ver,spare;} Record31;
_Static_assert(sizeof(Record31)<=PLAT_STORE_MAX,"save fits");
static Record31 buffer31;
static unsigned serial31,filled31;
static volatile uint8_t root31,snare31;
static const char *const notes31[]={"OFF","C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static const unsigned rates31[12][3]={
    {19136,18805,18990},
    {20274,19911,20131},
    {21479,21083,21340},
    {22757,22337,22610},
    {24110,23665,23954},
    {12772,12493,12616},
    {13531,13251,13374},
    {14336,14055,14186},
    {15188,14900,15046},
    {16091,15795,15950},
    {17048,16744,16908},
    {18062,17750,17925},
};
static const unsigned punch_rates31[12][3]={
    {18718,18707,16379},
    {19831,19820,17352},
    {21010,20998,18405},
    {22260,22260,19511},
    {23583,23583,20671},
    {12493,12421,10831},
    {13236,13183,11495},
    {14023,13983,12199},
    {14857,14814,12939},
    {15740,15713,13732},
    {16676,16657,14558},
    {17668,17648,15441},
};
#include "rates32.h"
static unsigned speed31[8],phase31[8];
static int previous31[8],next31[8];
static void tune_hit(unsigned j){
    unsigned k=root31;
    speed31[j]=0;age31[j]=0;
    int tuned=k&&(j==0||j==7||(j==3&&snare31));
    if(tuned||amount31){
        speed31[j]=!tuned?16384:kitrates32[kit31][k-1][j==0?0:j==7?1:2];
        previous31[j]=sample_render(&sample_voices[j]);
        next31[j]=sample_render(&sample_voices[j]);phase31[j]=0;
    }
}
static inline int pitched31(unsigned j){
    if(!speed31[j])return sample_render(&sample_voices[j]);
    int v=previous31[j]+(((next31[j]-previous31[j])*(int)phase31[j])>>14);
    phase31[j]+=(speed31[j]*pitch31)>>14;
    while(phase31[j]>=16384){
        phase31[j]-=16384; previous31[j]=next31[j]; next31[j]=sample_render(&sample_voices[j]);
    }
    return v;
}
static int read31(unsigned n){
    int bytes=plat_store_load(OBJ_SONG1+n,&buffer31,sizeof buffer31);
    if(bytes==(int)sizeof buffer31-12)buffer31.ver=0;
    else if(bytes!=(int)sizeof buffer31||buffer31.ver!=36)return 0;
    if(buffer31.ver){
        if(buffer31.width>100||buffer31.trim>18)return 0;
        for(int i=0;i<8;i++)if(buffer31.pan[i]>100)return 0;
    }
    if(
       buffer31.sig!=0x31334b50u||buffer31.root>12||buffer31.snare>1)return 0;
    for(unsigned i=0;i<NP;i++)if(buffer31.settings[i]>limits[i])return 0;
    Session *s=&buffer31.s;
    if(s->data.magic!=SONG_MAGIC||s->data.bpm<40||s->data.bpm>300||s->id>=26||buffer31.kit>=KIT_COUNT||s->pattern>=16||
       s->bar>=4||s->ink>=8||s->flow>6||s->reply>4||s->energy>100||s->seed>99||s->motion>9||s->live>1)return 0;
    for(unsigned i=0;i<16;i++)if(!s->data.length[i]||s->data.length[i]>4)return 0;
    for(unsigned i=0;i<8;i++)if(s->fx[i]>100)return 0;
    for(unsigned i=0;i<8;i++)for(unsigned k=0;k<7;k++)if(s->env[i][k]>100)return 0;
    return 1;
}
static void reset31(void){
    mixDefaults36();set_word(&hats_request,0);editor31=0;title31="READY";set_word(&section31,0);set_word(&reset_plan,0);set_word(&finished31,0);
    for(unsigned i=0;i<NP;i++)opts[i]=defaults31[i];
    set_word(&keys31,0);subpage31=page=voice=lp31=hp31=0;
    root31=snare31=serial31=filled31=0;
    for(unsigned j=0;j<8;j++){env31[j][0]=100;env31[j][1]=0;env31[j][2]=100;env31[j][3]=0;env31[j][4]=100;env31[j][5]=0;env31[j][6]=100;}
    fx31[0]=fx31[3]=100;fx31[1]=fx31[2]=fx31[4]=fx31[5]=fx31[6]=0;fx31[7]=55;
    for(unsigned j=0;j<16;j++)set_word(&columns[j],0);
    set_word(&record_mode,0);
}
static void session31(unsigned load){
    Session *s=&buffer31.s;
    if(playing){status="STOP FIRST";return;}
    if(load){
        if(!read31(slot)){status="EMPTY SLOT";return;}
        for(unsigned i=0;i<NP;i++)opts[i]=buffer31.settings[i];
        /* 0.32 left pad zero. Store the design one-based. */
        figure=buffer31.pad>=1&&buffer31.pad<=19?buffer31.pad-1:2;
        set_word(&hats_request,0);
        kit31=buffer31.kit;root31=buffer31.root;snare31=buffer31.snare;song=s->data; live_page=s->live; accept_style(s->id);
        if(!live_page){drop_mode=0;saved_flow=0;saved_reply=0;saved_energy=50;}
        pattern=s->pattern;bar=s->bar;motion=s->motion;
        flow_mode=s->flow;reply_mode=s->reply;energy_control=s->energy;
        variation=s->seed;ink=s->ink;follow_style();browsing=0;
        for(unsigned j=0;j<8;j++)fx31[j]=s->fx[j];
        for(unsigned j=0;j<8;j++)for(unsigned k=0;k<7;k++)env31[j][k]=s->env[j][k];
        for(unsigned j=0;j<16;j++)set_word(&columns[j],0);
        mixDefaults36();
        if(buffer31.ver){
            for(int i=0;i<8;i++)pan36[i]=buffer31.pan[i];
            width36=buffer31.width;trim36=buffer31.trim;
        }
        moonLink39=buffer31.ver==36&&buffer31.spare==0x4d;
        followMoon39();
        status="LOADED";
    }else{
        s->data=song;
        unsigned date=serial35();
        s->data.reserved[0]=date&255;s->data.reserved[1]=date>>8;
        s->skyHour=0xa0+hour35;
        s->live=live_page;s->id=get_word(&selected);
        s->pattern=pattern;s->bar=bar;s->motion=motion;
        s->flow=flow_mode;s->reply=reply_mode;s->energy=energy_control;
        s->seed=variation;s->ink=ink;
        for(unsigned j=0;j<8;j++)s->fx[j]=fx31[j];
        for(unsigned j=0;j<8;j++)for(unsigned k=0;k<7;k++)s->env[j][k]=env31[j][k];
        for(unsigned i=0;i<NP;i++)buffer31.settings[i]=opts[i];
        for(int i=0;i<8;i++)buffer31.pan[i]=pan36[i];
        buffer31.ver=36;buffer31.trim=trim36;buffer31.width=width36;buffer31.spare=moonLink39?0x4d:0;
        buffer31.sig=0x31334b50u;buffer31.revision=serial31+1;
        buffer31.pad=figure+1;buffer31.kit=kit31;buffer31.root=root31;buffer31.snare=snare31;
        if(plat_store_save(OBJ_SONG1+slot,&buffer31,sizeof buffer31)||!read31(slot)||buffer31.revision!=serial31+1)status="SAVE FAILED";
        else {serial31++;filled31|=1u<<slot;status="SAVED TO FLASH";}
    }
}
/* Gain contour at 32-sample intervals. Neutral defaults preserve the original samples. */
static inline int render31(unsigned j){
    int v=pitched31(j);
    if(!v&&sample_voices[j].position==sample_voices[j].frames)return 0;
    unsigned a=age31[j]++;
    if(!(a&31)){
        unsigned t=a>>5,attack=env31[j][1],tail=env31[j][2];
        unsigned g=gain[j]*env31[j][0]/100;
        if(t<attack)g=g*t/attack;
        else if(tail<100){
            unsigned span=8+tail*tail/16;
            g=t-attack>=span?0:g*(span-(t-attack))/span;
        }
        unsigned decay=env31[j][3]*3,sustain=env31[j][4],release=env31[j][5]*4,gate=env31[j][6]*5;
        if(t>=attack){
            unsigned dt=t-attack;
            unsigned level=dt<decay?100-(100-sustain)*dt/decay:sustain;
            if(gate<500&&dt>=decay+gate)level=dt>=decay+gate+release?0:level*(decay+gate+release-dt)/release;
            g=g*level/100;
        }
        amp31[j]=g;
    }
    return (v*(int)amp31[j])>>7;
}
static int filter36(int x,int *low,int *high){
    int lp=*low,hp=*high;
    int lo=fx31[0],hi=fx31[1],grit=fx31[2],wet=fx31[3],v=x;
    if(lo<100){
        lp+=((x-lp)*(lo*lo/4+4))>>12;
        v=lo?lp:0;
    }else lp=x;
    if(hi){hp+=((v-hp)*(hi*hi/4+12))>>12; v-=hp;}
    else hp=0;
    if(grit){
        int lim=65536-600*grit;
        v=clamp(v,-lim,lim);
    }
    *low=lp;*high=hp;return x+((v-x)*wet)/100;
}

static void startup31(void){
    reset31();
    for(unsigned j=0;j<4;j++)if(read31(j)){
        filled31|=1u<<j;
        if(buffer31.revision>serial31){serial31=buffer31.revision;slot=j;}
    }
    if(filled31){
        if(!read31(slot))return;
        ink=buffer31.s.ink;
        figure=buffer31.pad>=1&&buffer31.pad<=19?buffer31.pad-1:2;
        if(buffer31.ver)trim36=buffer31.trim;
        unsigned date=buffer31.s.data.reserved[0]+256u*buffer31.s.data.reserved[1],h=buffer31.s.skyHour;
        if(h>=0xa0&&h<0xb8&&date<36525)skySet35(date,h-0xa0);
    }
}
