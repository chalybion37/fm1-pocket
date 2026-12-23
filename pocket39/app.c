/* SPDX-License-Identifier: MPL-2.0 */
enum { TRACKS = 8, PATTERNS = 16, BARS = 4, STEPS = 16, SLOTS = 4,
       SAMPLE_RATE = 44100, STEP_CLOCK = SAMPLE_RATE * 60 };
#define SONG_MAGIC 0x31524D44u
/* White is index zero for all existing slot records. */
enum { INKS=8 };
static uint8_t ink;
static const uint16_t inks[INKS]={
    RGB(255,255,255), RGB(255,189,74), RGB(255,112,87), RGB(255,134,200),
    RGB(195,160,255), RGB(108,193,255), RGB(83,235,244), RGB(173,250,90)
};
static const char *const ink_names[INKS]={"WHITE","AMBER","CORAL","ROSE","VIOLET","BLUE","CYAN","LIME"};
#include "sky.h"
#include "grove.h"

typedef struct {
    uint32_t magic;
    uint16_t bpm;
    uint8_t reserved[2];
    uint16_t cells[PATTERNS][BARS][TRACKS];
    uint8_t length[PATTERNS];
} Song;

#ifdef PLAT_HOST
typedef struct {
    int32_t phase;
    int32_t level;
} Voice;
#endif

_Static_assert(sizeof(Song) <= PLAT_STORE_MAX, "Song must fit one A/B object");
static Song song;
#ifdef PLAT_HOST
static Voice voices[TRACKS];
#endif
static const uint8_t white[STEPS] = PLAT_WHITE_KEYS;
#ifdef PLAT_HOST
static const int32_t phase_delta[TRACKS] = {119, 233, 517, 301, 409, 601, 701, 859};
#endif
static const char *const track_names[TRACKS] = {
    "KICK", "CLAP", "HAT", "SNARE", "RIM", "PERC 2", "AUX 1", "TOM"
};

/* The panel publishes single-word commands. The audio interrupt owns voice and
 * clock state. The panel loads projects and writes flash only with transport stopped. */
static volatile uint8_t playing, play_pattern, live_step = 255;
static volatile uint8_t run_id;
static uint8_t audio_run_id;
static uint32_t clock_phase;
static uint8_t next_step;
static uint8_t track, pattern, bar, slot, project_page;
static uint8_t redraw = 1, drawn_step = 254;
static uint32_t last_buttons, last_keys;
static const char *status = "";
static volatile uint32_t overloads;

#include "samples.h"

void app_overload(void) { ++overloads; }
#ifdef PLAT_HOST
static uint32_t hit_count;
#endif

static void song_default(void)
{
    memset(&song, 0, sizeof song);
    song.magic = SONG_MAGIC;
    song.bpm = 140;
    for (unsigned i = 0; i < PATTERNS; ++i)
        song.length[i] = 1;
}

static void startup31(void);
static void boot36(void);
static uint32_t opened37;
static int intro37;
static void iris_reset(void);
static void recall_panel(unsigned fresh);
void app_init(void)
{
    playing = run_id = audio_run_id = 0;
    play_pattern = track = pattern = bar = slot = project_page = 0;
    live_step = 255;
    drawn_step = 254;
    redraw = 1;
    last_buttons = last_keys = overloads = 0;
    status = "";
#ifdef PLAT_HOST
    hit_count = 0;
#endif
    skyDefault35();iris_reset();
    kit_reload();
    song_default();
    recall_panel(1);startup31();boot36();
}

#include "evolve.h"
#include "drop.h"
#include "riddim.h"
#include "organic.h"
#include "bank.h"
#include "hats.h"
#include "mailbox.h"
static PocketWord hats_request;
static unsigned hats_left;
static uint32_t hats_key;
#include "energy.h"
static volatile uint8_t flow_mode;
static unsigned arc_len,arc_start,arc_energy;
static volatile uint8_t drop_mode;
#include "reply.h"
#include "mailbox.h"
static Reply dialog;
static volatile uint8_t reply_mode;
static PocketWord taps;
static const char *const labels[]={"USER KIT","ANSWER","ECHO","GAPS","MIRROR"};
static volatile uint8_t motion, variation;
static unsigned cycle, depth, key_seed, gain[8];
static void number2(char out[3], unsigned n);
static unsigned monitor_on;
static void accept_style(unsigned);
static void follow_style(void);
static uint8_t browsing,live_page;
static PocketWord selected, pending_style, public_bar, public_hats;


static volatile uint8_t energy_control;
#include "stage.h"
#include "time39.h"
#include "live.h"
#include "iris.h"
#include "monitor.h"
#include "night.h"
static void iris_reset(void){
    set_word(&iris_enabled,0);set_word(&iris_levels,0);
    figure=2;iris_frames=iris_phase=iris_time=0;
    monitor_reset(0);
}
static void boot36(void){
    set_word(&armed39,0);set_word(&clock39,0);part39=0;
    homeLayout42=FX42;blocked40=0;set_word(&keys31,0);
    moonLink39=1;followMoon39();
    accept_style(22);follow_style();song.bpm=bank[22].bpm;
    plugged36=plat_headphones();spread36=0;gain36=256;fadeIn36=0;
    opened37=plat_ms();last35=opened37-125;intro37=1;
    play_pattern=pattern;run_id=1;playing=1;
}
static void trigger(unsigned i,unsigned level)
{
        if (kit_ready)
            { gain[i]=level; sample_start(i); tune_hit(i); }
#ifdef PLAT_HOST
        else {
            voices[i].phase = 0;
            voices[i].level = 49152;
        }
        ++hit_count;
#endif
}
static unsigned roll_count,roll_half;
static void roll_hit32(void){
    unsigned velocity=roll_count<24?45+roll_count*3:117;
    if(roll_count<24)++roll_count;
    trigger(3,velocity);mask31|=1u<<3;
    set_word(&columns[cur_column],mask31);
}
/* Performance hits share the step clock but never enter Reply or REC. */
static void fill40(unsigned half){
    unsigned n=live_step&15;
    unsigned bits=(white40>>4)&15;
    if(half)bits&=12;
    if(n&1)bits&=~1u;
    if(half && (n&3)<2)bits&=~8u;
    static const unsigned lanes[]={0,1,2,7};
    for(unsigned k=0;k<4;k++)if(bits&(1u<<k)){
        unsigned lane=lanes[k],bit=1u<<lane;
        if(!half&&(mask31&bit))continue;
        trigger(lane,half?68:((n&1)?84:111));
        mask31|=bit;
    }
    if(bits)set_word(&columns[cur_column],mask31);
}
static void fire_step(unsigned p, unsigned step)
{
    cur_column=step%16;mask31=0;
    if(!cur_column){
        if(get_word(&record_mode)==1&&cycle)set_word(&record_mode,2);
        unsigned change=take_word(&pending_style);
        if(change){set_word(&record_mode,0);accept_style(change-1);
            memset(&dialog,0,sizeof dialog);set_word(&phrase41,0);
            style_origin=cycle;hats_left=0;}
        depth=motion;
        unsigned requested=variation;
        if(key_seed!=requested)valid31=0;
        key_seed=requested;set_word(&applied41,key_seed);
        if(take_word(&reset_plan)){style_origin=cycle;hats_left=0;set_word(&record_mode,0);}
        unsigned rel=cycle-style_origin;
        if(drop_mode&&!plan31(get_word(&selected),rel,key_seed)){
            app_panic();set_word(&finished31,1);return;
        }
        if(!drop_mode)arc_energy=50;
        if(!cycle)hats_left=0;
        unsigned previous=hats_left;if(hats_left)--hats_left;
        unsigned request=take_word(&hats_request);
        if(request)hats_left=request==2?0:span31[opts[SPAN]];
        else if(!previous&&drop_mode)hats_left=air31(rel,clamp((int)arc_energy+energy_control-50,0,100),key_seed);
        if(hats_left)hats_key=salt32(key_seed+cycle);
        ++cycle;
        set_word(&public_bar,cycle);
        set_word(&public_hats,hats_left);
    }
    uint8_t drop[8]={0};
    unsigned active=drop_mode, local=cycle-1-style_origin;
    if(active>=5)bank_step(active-5,local,step%16,key_seed,drop,scene31.code);
    else if(active>=3)organic_step(local,step%16,key_seed,active==4,drop,scene31.code);
    else if(active==2)riddim_step(local,step%16,key_seed,drop,scene31.code);
    else if(active){
        char c=scene31.code;
        unsigned b=c=='U'?scene31.local%4:c=='X'||c=='I'||c=='O'?12+local%2:c=='B'||c=='H'?16+local%8:4+local%8;
        drop_step(b,step%16,key_seed,drop);
    }
    if(active)shape31(local,step%16,key_seed,drop);
    for(unsigned i=0;i<8;i++){
        uint16_t mask=song.cells[p][step/STEPS][i];
        unsigned level=active?drop[i]:groove(i,step%16,cycle-1,depth,key_seed,mask);
        if(active||flow_mode){
            int amount=clamp((flow_mode?(int)arc_energy:50)+(int)energy_control-50,0,100);
            level=dynamic_level(i,step%16,level,amount,flow_mode==2);
        }
        if(reply_mode && (dialog.out[step%16] & (1u<<i)) && level<100)
            level=100;
        if(hats_left)level=hats_voice(i,step%16,level,hats_left,hats_key);
        if(get_word(&record_mode)==2)level=recorded[cur_column][i];
        else recorded[cur_column][i]=(uint8_t)level;
        if(level){mask31|=1u<<i;trigger(i,level);}
    }
    set_word(&columns[cur_column],mask31);
}

#ifdef PLAT_HOST
/* Short diagnostic tones exercise simultaneous step events. They occupy no
 * sample flash and deliberately use no mixer effects or imported sounds. */
static int32_t diagnostic_sample(void)
{
    int32_t mixed = 0;
    for (unsigned i = 0; i < TRACKS; ++i) {
        Voice *voice = &voices[i];
        if (voice->level == 0)
            continue;
        int32_t phase = voice->phase;
        int32_t triangle = phase < 16384 ? phase - 8192 : 24575 - phase;
        mixed += (triangle * (voice->level >> 8)) >> 3;
        voice->phase = (phase + phase_delta[i]) & 32767;
        voice->level -= (voice->level >> 9) + 1;
    }
    return mixed;
}

#endif

void app_render(int32_t *lr, uint32_t frames, uint32_t master_q12)
{
    /* Drain inbound MIDI so a noisy USB source cannot fill its queue. */
    uint32_t packet;
    int port;
    for (unsigned i = 0; i < 16 && plat_midi_in(&packet, &port); ++i) if(port==PORT_USB)usbClock39(packet);
    const unsigned p = play_pattern;
    unsigned speed = (unsigned)song.bpm * 4u;
    const unsigned length = (unsigned)song.length[p] * STEPS;
    if (!playing) {
        memset(lr, 0, frames * 2u * sizeof *lr);
        return;
    }
    if (audio_run_id != run_id) {
        audio_run_id = run_id;
        memset(sample_voices, 0, sizeof sample_voices);
#ifdef PLAT_HOST
        memset(voices, 0, sizeof voices);
#endif
        roll_count=roll_half=0;lp31=hp31=0;startfx31();
        for(unsigned k=0;k<16;k++)set_word(&columns[k],0);
        period31=STEP_CLOCK;clock_phase = STEP_CLOCK;
        next_step = 0; cycle=style_origin=arc_len=0;
        memset(&dialog,0,sizeof dialog);
    }
    block31(frames);
    if(!(fxmask&1024u))roll_count=0;
    unsigned meter=get_word(&iris_enabled),peaks[3]={0};
    for (uint32_t i = 0; i < frames; ++i) {
        if (clock_phase >= period31) {
            clock_phase -= period31;
            static unsigned swing31;
            if(!(next_step&1))swing31=(STEP_CLOCK/100)*opts[SWING];
            period31=(next_step&1)?STEP_CLOCK-swing31:STEP_CLOCK+swing31;
            if (next_step >= length)
                next_step = 0;
            if(!(next_step%16)){
                if(reply_mode)respond(&dialog,reply_mode);else memset(&dialog,0,sizeof dialog);
                unsigned answer=0;
                for(unsigned s=0;s<16;s++)answer|=dialog.out[s];
                set_word(&phrase41,answer?2:0);
            }
            fire_step(p, next_step);
            if(!playing){memset(lr+2*i,0,(frames-i)*2*sizeof *lr);return;}
            speed=(unsigned)song.bpm*4u;
            live_step = next_step++;
            roll_half=0;
            if(white40&240)fill40(0);
            if((fxmask&1024u)&&!(mask31&8u))roll_hit32();
        }
        if(!i){
            unsigned hits=take_word(&taps);
            unsigned soft=(hits>>8)&~hits;hits=(hits|soft)&255u;
            if(reply_mode&&hits){
                dialog.in[live_step%16]|=(uint8_t)hits;
                set_word(&phrase41,1);
            }
            for(unsigned lane=0;lane<8;lane++)
                if(hits&(1u<<lane)){
                    unsigned velocity=(soft&(1u<<lane))?68:128;
                    trigger(lane,velocity);mask31|=1u<<lane;
                    if(get_word(&record_mode)!=2)recorded[cur_column][lane]=velocity;
                    set_word(&columns[cur_column],mask31);
                }
        }
        if(((fxmask&1024u)||(white40&192))&&!roll_half&&clock_phase>=period31/2u){
            roll_half=1; if(fxmask&1024u)roll_hit32();
            if(white40&192)fill40(1);
        }
        clock_phase += speed;
        int mixed=0,side=0;
        if(kit_ready){
            static const uint8_t groups[8]={0,1,2,1,1,2,2,0};
            for(unsigned j=0;j<TRACKS;j++){
                int v=laneLevel40(j,render31(j));mixed+=v;
                if(spread36)side+=v*weights36[j];
                if(meter&&!(i&3u)){
                    unsigned g=groups[j],mag=v<0?-v:v;
                    if(mag>peaks[g])peaks[g]=mag;
                }
            }
            side36=side/50;
            if(fx31[0]<100||fx31[1]||fx31[2]){
                mixed=filter36(mixed,&lp31,&hp31);
                side36=filter36(side36,&sideLP36,&sideHP36);
            }
            mixed=effects31(mixed);
        }else{
            side36=0;
#ifdef PLAT_HOST
            mixed=diagnostic_sample()>>5;
#endif
        }
        output36(lr+2*i,mixed,master_q12);
    }
    if(meter)iris_meter(peaks,master_q12);
}

void app_panic(void)
{
    playing = 0;set_word(&hats_request,0);set_word(&record_mode,0);
    set_word(&pending_style,0);set_word(&public_hats,0);set_word(&public_bar,0);
    live_step = 255;
}

static void number2(char out[3], unsigned n)
{
    out[0] = (char)('0' + n / 10u);
    out[1] = (char)('0' + n % 10u);
    out[2] = 0;
}

static void draw_header(void)
{
    char value[4];
    cv_begin(240, 40, BAR_COLOR);
    stamp34(153,7,project_page?4:2);
    cv_text(9, 6, &FONT_B, project_page ? "SLOTS   GLO MOON" : "CHANNEL RACK", TEXT);
    value[0] = (char)('0' + song.bpm / 100u);
    number2(value + 1, song.bpm % 100u);
    cv_text(186, 9, &FONT_XS, song.bpm < 100 ? value + 1 : value, ACCENT);
    cv_text(207, 9, &FONT_XS, "BPM", DIM);
    if (project_page) {
        cv_text(9,24,&FONT_XS,"K1 SLOT   K2 INK",DIM);
        cv_text(100,24,&FONT_XS,ink_names[ink],TEXT);
    } else {
        cv_text(9, 27, &FONT_XS, "PATTERN", DIM);
        number2(value, pattern + 1u);
        cv_text(56, 27, &FONT_XS, value, ACCENT);
        cv_text(74,27,&FONT_XS,"MOV",DIM);
        number2(value,motion);
        cv_text(95,27,&FONT_XS,value,ACCENT);
        number2(value,variation);
        cv_text(116,27,&FONT_XS,value,TEXT);
        cv_text(156, 27, &FONT_XS, "BAR", DIM);
        number2(value, bar + 1u);
        cv_text(179, 27, &FONT_XS, value, ACCENT);
        cv_text(202, 27, &FONT_XS, playing ? "PLAY" : "STOP", TEXT);
    }
    cv_blit(0, 0);
}

static unsigned grid_x(unsigned step)
{
    return 60u + step * 10u + (step / 4u) * 2u;
}

static void draw_rack(void)
{
    for (unsigned i = 0; i < TRACKS; ++i) {
        cv_begin(240, 19, BG);
        cv_rect(6, 1, 228, 16, i == track ? SELECTED : ROW);
        if (i == track)
            cv_rect(6, 1, 2, 16, ACCENT);
        cv_text(12, 5, &FONT_XS, track_names[i], TEXT);
        for (unsigned step = 0; step < STEPS; ++step) {
            unsigned group = (step / 4u) & 1u;
            unsigned hit = song.cells[pattern][bar][i] & (1u << step);
            uint16_t color = hit ? TEXT : (group ? shade34(10) : shade34(3));
            cv_rect(grid_x(step), 4, 8, 10, color);
        }
        cv_blit(0, 49 + i * 19);
    }
}

#include "views.h"
#include "arrange_ui.h"
static void draw_project_slots(void)
{
    for (unsigned i = 0; i < SLOTS; ++i) {
        char label[] = "SONG 1";
        label[5] += (char)i;
        cv_begin(240, 38, BG);
        soft34(8, 5, 224, 28, i == slot ? TEXT : BAR_COLOR);
        cv_text(17, 14, &FONT_B, label, i == slot ? BG : TEXT);
        cv_text(149,14,&FONT_XS,(filled31&(1u<<i))?"SAVED":"EMPTY",i==slot?BG:TEXT);
        cv_blit(0, 49 + i * 38);
    }
}

static void draw_playhead(uint8_t step)
{
    cv_begin(240, 9, BG);
    if (!project_page && playing && pattern == play_pattern &&
        step < BARS * STEPS && step / STEPS == bar)
        cv_rect(grid_x(step % STEPS), 1, 8, 3, TEXT);
    cv_blit(0, 40);
}

static void draw_footer(void)
{
    cv_begin(240, 39, BAR_COLOR);
    cv_text(8, 5, &FONT_XS, *status ? status : project_page ? "TUNING" : kit_ready ? (drop_mode>=5 ? style_labels[drop_mode-5] : drop_mode==4 ? "MYCELIUM" : drop_mode==3 ? "CANOPY" : drop_mode==2 ? "RIDDIM" : drop_mode ? "US DROP" : labels[reply_mode]) : "NO KIT", ACCENT);
    if (overloads&&!project_page)
        cv_text(181, 5, &FONT_XS, "CPU PEAK", ACCENT);
    if(project_page&&!*status){
        cv_text(88,5,&FONT_XS,"KEY",DIM);cv_text(113,5,&FONT_XS,notes31[root31],TEXT);
        cv_text(142,5,&FONT_XS,snare31?"SNARE 5TH":"SNARE DRY",TEXT);
    }
    cv_text(8, 22, &FONT_XS, project_page ? "K3 KEY  K4 SNARE  OCT+ LOAD"
                                           : playing && reply_mode ? "KEYS PLAY    REPLY NEXT BAR" : "K1 TRACK   KEYS STEP   OCT BAR", DIM);
    cv_blit(0, 201);
}

void app_say(const char *heading, const char *detail)
{
    (void)heading;
    (void)detail;
}

static void input(void)
{
    uint32_t buttons = plat_buttons(), keys = plat_keys();
    uint32_t pressed = buttons & ~last_buttons, note_down = keys & ~last_keys;
    int32_t turn[NE];
    for (int i = 0; i < NE; ++i)
        turn[i] = plat_enc(i);
    static const uint8_t black[]=PLAT_BLACK_KEYS;
    unsigned priorCount=drumKeys42(layout42());uint32_t priorKeys=last_keys;
    blocked40&=keys;
    if(live_page&&!project_page&&page==MAIN&&!get_word(&iris_enabled)&&
       (pressed&((1u<<B_OCTDN)|(1u<<B_OCTUP)))){
        int delta=!!(pressed&(1u<<B_OCTUP))-!!(pressed&(1u<<B_OCTDN));
        if(flow_mode!=6)homeLayout42=((int)homeLayout42+LAYOUTS42+delta)%LAYOUTS42;
    }
    last_buttons = buttons;
    last_keys = keys;
    int jack=plat_headphones();
    if(jack!=plugged36){plugged36=jack;redraw=1;listen36=0;}
    int was_intro=intro37;
    if(pressed||note_down)intro37=0;
    for(int k=0;k<NE;k++)if(turn[k])intro37=0;
    if(was_intro&&!intro37)redraw=1;
    if (pressed)status="";
    if(pressed&((1u<<B_HOME)|(1u<<B_GLO)|(1u<<B_LFO)))page=MAIN;
    if(live_page&&!project_page){
        if(pressed&((1u<<B_FX)|(1u<<B_ENV)|(1u<<B_SEQ)))set_word(&iris_enabled,0);
        if(pressed&(1u<<B_FX)){subpage31=page==FILTER?(subpage31+1)%3:0;page=FILTER;}
        if(pressed&(1u<<B_ENV)){
            subpage31=page==SHAPE?!subpage31:0;
            page=SHAPE;
        }
        if(pressed&(1u<<B_REC)){
            if(!playing)status="PLAY THEN REC";
            else{
                set_word(&record_mode,get_word(&record_mode)?0:1);
                status=get_word(&record_mode)?"":"GENERATOR ON";
            }
        }
        if(pressed&(1u<<B_ARP)){
            if(page!=GRID)page=MAIN;
            browsing=0;follow_style();set_word(&iris_enabled,0);
            toggle_hats33();
        }
    }
    if(pressed&((1u<<B_HOME)|(1u<<B_GLO)|(1u<<B_SEQ)|(1u<<B_PLAY)))set_word(&iris_levels,0);
    if(pressed&((1u<<B_HOME)|(1u<<B_GLO)|(1u<<B_SEQ)))set_word(&iris_enabled,0);
    if((pressed&(1u<<B_EDIT))&&live_page&&!project_page){
        if(get_word(&iris_enabled))monitor_reset(!monitor_on);
        else{editor31=page==ARRANGE?(editor31+1)%4:0;page=ARRANGE;browsing=0;}
    }
    if((pressed&(1u<<B_LFO))&&live_page&&!project_page){
        set_word(&iris_levels,0);
        set_word(&iris_enabled,!get_word(&iris_enabled));
    }
    if(get_word(&iris_enabled)){
        int change=turn[EN_K1]%19+!!(pressed&(1u<<B_OCTUP))-!!(pressed&(1u<<B_OCTDN));
        if(change||turn[EN_K2]){
            figure=((int)figure+38+change)%19;
            ink=((int)ink+INKS+turn[EN_K2]%INKS)%INKS;
            redraw=1;
        }
        turn[EN_K1]=turn[EN_K2]=0;
    }
    if (pressed & (1u << B_PLAY)) {
        browsing=0;follow_style();
        if (playing) {
            if(page==GRID)page=MAIN;
            app_panic();
        } else {
            set_word(&taps,0);
            play_pattern = pattern;
            ++run_id;
            playing = 1;
        }
    }
    if(pressed&(1u<<B_HOME)){
        project_page=0;browsing=0;set_word(&pending_style,0);follow_style();
        if(!live_page && playing)status="STOP FOR LIVE";
        else if(!live_page){flow_mode=saved_flow;reply_mode=saved_reply;energy_control=saved_energy;live_page=1;drop_mode=engine_id(get_word(&selected));}
    }
    if((pressed&(1u<<B_SEQ))&&live_page){
        if(playing){page=page==GRID?MAIN:GRID;browsing=0;follow_style();}
        else{page=MAIN;saved_flow=flow_mode;saved_reply=reply_mode;saved_energy=energy_control;live_page=0;drop_mode=0;reply_mode=0;flow_mode=0;energy_control=50;browsing=0;}
    }
    if (pressed & (1u << B_GLO)) {
        project_page = project_page==1?2:1;browsing=0;follow_style();
    }
    if (pressed & ((1u << B_SEQ) | (1u << B_HOME)))
        project_page = 0;
    if(project_page==2){
        if(turn[EN_K1]||turn[EN_K2]||turn[EN_K3]||turn[EN_K4]){
            year35=clamp(year35+turn[EN_K1],2000,2099);
            month35=clamp(month35+turn[EN_K2],1,12);
            day35=clamp(day35+turn[EN_K3],1,days35(year35,month35));
            hour35=clamp(hour35+turn[EN_K4],0,23);
            epoch35=plat_ms();lunar35();moonLink39=1;followMoon39();redraw=1;status="";
        }
    }else if (project_page) {
        if(turn[EN_K2]){
            ink=(uint8_t)(((int)ink+INKS+turn[EN_K2]%INKS)%INKS);
            status="";redraw=1;
        }
        slot = (uint8_t)clamp(slot + turn[EN_K1], 0, SLOTS - 1);
        if(turn[EN_K3])root31=clamp(root31+turn[EN_K3],0,12);
        if(turn[EN_K4])snare31=clamp(snare31+turn[EN_K4],0,1);
        if(turn[EN_K3]||turn[EN_K4]){status="";redraw=1;}
        if(pressed & (1u << B_OCTUP))session31(1);
    } else if(live_page){
        if(page==ARRANGE){
            if(pressed&(1u<<B_OCTUP))editor31=(editor31+1)%4;
            if(pressed&(1u<<B_OCTDN))editor31=(editor31+3)%4;
            if(editor31==3&&turn[EN_PRESET]){
                moonLink39=turn[EN_PRESET]>0;
                followMoon39();redraw=1;status="";
            }
            static const int knobs31[]={EN_K1,EN_K2,EN_K3,EN_K4};
            for(unsigned k=0;k<4;k++){
                int delta=turn[knobs31[k]];turn[knobs31[k]]=0;
                unsigned index=editor31*4+k;
                if(delta){
                    if(index==CHAOS&&moonLink39){status="LOCKED   PRESET- TO EDIT";redraw=1;continue;}
                    opts[index]=clamp(opts[index]+delta,0,limits[index]);redraw=1;status="";
                    if(index==FORM||index==PATH||index==PACE||index==MINS)set_word(&reset_plan,1);
                }
            }
            if(pressed&(1u<<B_SEL)){set_word(&reset_plan,1);status="";pressed&=~(1u<<B_SEL);}
            turn[EN_SELECT]=turn[EN_PRESET]=0;
        }
        if(page==FILTER||page==SHAPE){
            browsing=0;
            if(pressed&(1u<<B_OCTUP))subpage31=(subpage31+1)%(page==FILTER?3:2);
            if(pressed&(1u<<B_OCTDN))subpage31=(subpage31+(page==FILTER?2:1))%(page==FILTER?3:2);
            if(page==FILTER&&subpage31==2&&turn[EN_PRESET]&&plugged36==1){
                listen36=((int)listen36+4+turn[EN_PRESET]%4)%4;redraw=1;
            }
            static const int knobs[]={EN_K1,EN_K2,EN_K3,EN_K4};
            for(int i=0;i<4;i++){
                int delta=turn[knobs[i]];turn[knobs[i]]=0;
                if(delta){
                    if(page==FILTER&&subpage31==2){
                        if(i==0)voice=clamp((int)voice+delta,0,7);
                        if(i==1)pan36[voice]=clamp((int)pan36[voice]+delta,0,100);
                        if(i==2)width36=clamp((int)width36+delta,0,100);
                        if(i==3)trim36=clamp((int)trim36+delta,0,18);
                    }else if(page==FILTER)fx31[4*subpage31+i]=clamp(fx31[4*subpage31+i]+delta,0,100);
                    else if(subpage31)env31[voice][3+i]=clamp(env31[voice][3+i]+delta,0,100);
                    else if(i==0)voice=clamp((int)voice+delta,0,7);
                    else env31[voice][i-1]=clamp(env31[voice][i-1]+delta,0,100);
                    redraw=1;
                }
            }
            if(pressed&(1u<<B_SEL)){
                if(page==FILTER&&subpage31==2)mixDefaults36();
                else if(page==FILTER&&subpage31){fx31[4]=fx31[5]=fx31[6]=0;fx31[7]=55;}
                else if(page==FILTER){fx31[0]=fx31[3]=100;fx31[1]=fx31[2]=0;}
                else if(subpage31){env31[voice][3]=env31[voice][5]=0;env31[voice][4]=100;env31[voice][6]=100;}
                else{env31[voice][0]=env31[voice][2]=100;env31[voice][1]=0;}
                pressed&=~(1u<<B_SEL);status="RESET";
            }
            turn[EN_PRESET]=0;
        }
        /* Show style browsing on Home so SEL never confirms a hidden choice. */
        if(page==GRID&&(turn[EN_PRESET]||(pressed&(1u<<B_SEL))))page=MAIN;
        live_controls(turn,pressed,note_down);
    } else {
        if(!(buttons & (1u<<B_SEQ))) track = (uint8_t)clamp(track + turn[EN_K1], 0, TRACKS - 1);
        if ((buttons & (1u<<B_SEQ)) && !(buttons & (1u<<B_HOME))) {
            if(playing && (pressed & (1u<<B_HOME))){
                set_word(&hats_request,1);
                status="";
            }
            if(!playing && (pressed & (1u<<B_OCTUP))){
                flow_mode=(flow_mode+1)%3;
                status=flow_mode==2?"DJ SET":flow_mode?"LOOP":"FLOW OFF";
            }
            if(!playing) reply_mode=clamp((int)reply_mode+turn[EN_K1],0,4);
            motion=clamp(motion+turn[EN_SELECT],0,9);
            variation=clamp(variation+turn[EN_PRESET],0,99);
        } else {
        song.bpm = (uint16_t)clamp(song.bpm + turn[EN_SELECT], 40, 300);
        if (turn[EN_PRESET]) {
            pattern = (uint8_t)clamp(pattern + turn[EN_PRESET], 0, PATTERNS - 1);
            bar = 0;
        }
        }
        int bar_delta = (buttons & (1u<<B_SEQ)) ? 0 : !!(pressed & (1u << B_OCTUP)) - !!(pressed & (1u << B_OCTDN));
        bar = (uint8_t)clamp(bar + bar_delta, 0, BARS - 1);
        uint16_t toggles = 0;
        for (unsigned i = 0; i < STEPS; ++i)
            if (note_down & (1u << white[i]))
                toggles |= (uint16_t)(1u << i);
        if(playing && reply_mode){
            if(toggles) add_hits(&taps,(toggles|(toggles>>8))&255u);
        } else if (toggles) {
            song.cells[pattern][bar][track] ^= toggles;
            if (song.length[pattern] <= bar)
                song.length[pattern] = bar + 1u;
            redraw = 1;
        }
    }
    if(pressed & (1u<<B_SAVE)){session31(0);if(!playing&&live_page){page=MAIN;set_word(&iris_enabled,0);}}
    if (pressed || turn[EN_K1] || turn[EN_SELECT] || turn[EN_PRESET])
        redraw = 1;
    if(page!=FILTER||subpage31!=2||project_page)listen36=0;
    /* Do not re-trigger a key carried over from a menu or transport stop. */
    if(!live_page||project_page||!playing)blocked40|=keys;
    unsigned held=0,lit40=keys&~blocked40;
    if(live_page&&!project_page&&playing){
        for(unsigned j=0;j<11;j++)if(lit40&(1u<<black[j]))held|=1u<<j;
        /* A key crossing from drum to FX must be released before it can
         * trigger. FX that stay mapped (including black keys) keep sounding. */
        unsigned count=drumKeys42(layout42());
        for(unsigned j=count;j<priorCount;j++)blocked40|=(keys&priorKeys)&(1u<<white[j]);
        lit40=keys&~blocked40;
        for(unsigned j=count;j<16;j++)if(lit40&(1u<<white[j]))held|=1u<<(11+j);
    }
    if(held!=get_word(&keys31)){set_word(&keys31,held);redraw=1;}
    uint32_t leds = 0;
    if(live_page&&!project_page){
        if(playing&&live_step<64)leds=held?lit40:1u<<white[live_step%16];
    }else if (!project_page)
        for (unsigned i = 0; i < STEPS; ++i)
            if (song.cells[pattern][bar][track] & (1u << i))
                leds |= 1u << white[i];
    plat_leds(playing ? 1u << B_PLAY : 0, leds);
}

void app_input_only(void) { input(); }

void app_ui_init(void)
{
    lcd_fill(0, 0, 240, 240, BG);
    redraw = 1;
}

void app_frame(void)
{
    if(advance35(plat_ms()))redraw=1;
    input();
    timePanel39();followMoon39();
    if(take_word(&finished31)){status="SONG COMPLETE";redraw=1;}
    uint8_t step = live_step;
    static uint32_t seen_overloads;
    if (seen_overloads != overloads) {
        redraw = 1;
        seen_overloads = overloads;
        if(get_word(&iris_enabled)){set_word(&iris_enabled,0);status="CPU PEAK - IRIS OFF";}
    }
    if(intro37){
        uint32_t now=plat_ms();
        if(now-opened37<3000u){
            if(redraw||now-last35>=125u){last35=now;forest37(now/125u,redraw);}
            redraw=0;return;
        }
        intro37=0;redraw=1;
    }
    if(live_page&&!project_page){
        static unsigned shown_bar;
        unsigned now_bar=get_word(&public_bar);
        if(page){
            static unsigned lastPhrase;
            if(page==GRID&&lastPhrase!=get_word(&phrase41)){lastPhrase=get_word(&phrase41);redraw=1;}
            if(page==ARRANGE){if(redraw||shown_bar!=now_bar)arrangement31();}
            else if(redraw||shown_bar!=now_bar||(page==GRID&&drawn_step!=step))stage_draw(redraw||shown_bar!=now_bar);
            shown_bar=now_bar;drawn_step=step;redraw=0;return;
        }
        if(get_word(&iris_enabled))iris_draw(redraw||shown_bar!=now_bar);
        else if(redraw||shown_bar!=now_bar)live_draw();
        else {
            if(drawn_step!=step)live_strip();
            if(plat_ms()-last35>=125)grove35();
        }
        monitor_draw(redraw||shown_bar!=now_bar);
        shown_bar=now_bar;drawn_step=step;redraw=0;
        return;
    }
    if(project_page==2){if(redraw)calendar35();redraw=0;return;}
    if (redraw) {
        draw_header();
        if (project_page)
            draw_project_slots();
        else
            draw_rack();
        draw_footer();
    }
    if (redraw || drawn_step != step) {
        draw_playhead(step);
        drawn_step = step;
    }
    redraw = 0;
}


#ifdef PLAT_HOST
int app_expect(const char *name, int *value)
{
    if(!strcmp(name,"engine"))*value=drop_mode;
    else if(!strcmp(name,"queuedhats"))*value=get_word(&hats_request);
    else if(!strcmp(name,"subpage"))*value=subpage31;
    else if(!strcmp(name,"voice"))*value=voice;
    else if(!strcmp(name,"vrel"))*value=env31[voice][5];
    else if(!strcmp(name,"pan"))*value=pan36[voice];
    else if(!strcmp(name,"width"))*value=width36;
    else if(!strcmp(name,"trim"))*value=trim36;
    else if(!strcmp(name,"listen"))*value=listen36;
    else if(!strcmp(name,"forest"))*value=intro37;
    else if(!strcmp(name,"route"))*value=scene31.path;
    else if(!strcmp(name,"chaos"))*value=opts[CHAOS];
    else if(!strcmp(name,"linked"))*value=moonLink39;
    else if(!strcmp(name,"date"))*value=year35*10000+month35*100+day35;
    else if(!strcmp(name,"utc"))*value=hour35;
    else if(!strcmp(name,"lit"))*value=pct35;
    else if(!strcmp(name,"lunar"))*value=(phase35+50000)/100000;
    else if(!strcmp(name,"calls")||!strcmp(name,"answers")){
        *value=0;
        for(unsigned i=0;i<16;i++)*value|=name[0]=='c'?dialog.in[i]:dialog.out[i];
    }
    else if(!strcmp(name,"layout"))*value=layout42();
    else if(!strcmp(name,"pads"))*value=pads41();
    else if(!strcmp(name,"density"))*value=opts[DENS];
    else if(!strcmp(name,"appliedseed"))*value=get_word(&applied41);
    else if(!strcmp(name,"phrase"))*value=get_word(&phrase41);
    else if(!strcmp(name,"heldfx"))*value=get_word(&keys31);
    else if(!strcmp(name,"release"))*value=env31[0][5];
    else if(!strcmp(name,"room"))*value=fx31[6];
    else if(!strcmp(name,"form"))*value=opts[FORM];
    else if(!strcmp(name,"path"))*value=opts[PATH];
    else if(!strcmp(name,"familiar"))*value=opts[FAM];
    else if(!strcmp(name,"duration"))*value=scene31.len;
    else if(!strcmp(name,"part"))*value=scene31.code;
    else if(!strcmp(name,"kitid"))*value=kit31;
    else if(!strcmp(name,"root"))*value=root31;
    else if(!strcmp(name,"snare"))*value=snare31;
    else if(!strcmp(name,"page"))*value=page;
    else if(!strcmp(name,"held"))*value=get_word(&record_mode);
    else if(!strcmp(name,"slot"))*value=slot;
    else if(!strcmp(name,"seed"))*value=variation;
    else if(!strcmp(name,"energy"))*value=energy_control;
    else if(!strcmp(name,"lowpass"))*value=fx31[0];
    else if(!strcmp(name,"level"))*value=env31[0][0];
    else if(!strcmp(name,"mask"))*value=get_word(&columns[0]);
    else if(!strcmp(name,"monitor")) *value=monitor_on;
    else if(!strcmp(name,"figure")) *value=figure;
    else if(!strcmp(name,"iris")) *value=get_word(&iris_enabled);
    else if(!strcmp(name,"meter")) *value=get_word(&iris_levels);
    else if(!strcmp(name,"draws")) *value=iris_frames;
    else if(!strcmp(name,"ink")) *value=ink;
    else if(!strcmp(name,"style")) *value=get_word(&selected);
    else if(!strcmp(name,"pending")) *value=get_word(&pending_style);
    else if(!strcmp(name,"live")) *value=live_page;
    else if(!strcmp(name,"bars")) *value=get_word(&public_bar);
    else if(!strcmp(name,"hats")) *value=get_word(&public_hats);
    else if(!strcmp(name,"flow")) *value=flow_mode;
    else if(!strcmp(name,"reply")) *value=reply_mode;
    else if(!strcmp(name,"userkit")) *value=kit_user;
    else if (!strcmp(name, "cells"))              *value = song.cells[pattern][bar][track];
    else if (!strcmp(name, "length"))        *value = song.length[pattern];
    else if (!strcmp(name, "pattern"))       *value = pattern;
    else if (!strcmp(name, "step"))          *value = live_step;
    else if (!strcmp(name, "playing"))       *value = playing;
    else if (!strcmp(name, "bpm"))           *value = song.bpm;
    else if (!strcmp(name, "kit"))           *value = kit_ready;
    else if (!strcmp(name, "hits"))          *value = hit_count;
    else return 0;
    return 1;
}
#endif
