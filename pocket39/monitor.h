/* SPDX-License-Identifier: MPL-2.0 */
/* Main-loop telemetry only. No logging to flash. */
static unsigned monitor_peak,monitor_fps,monitor_draws;
static uint32_t monitor_time;
static void monitor_reset(unsigned enabled){
    monitor_on=enabled;
    monitor_time=plat_ms();
    monitor_draws=iris_frames;
    monitor_peak=monitor_fps=0;
}
static void monitor_number(char *p,unsigned n){
    if(n>999){p[0]=p[1]=p[2]='+';return;}
    p[0]=n>=100?'0'+n/100:' ';
    p[1]=n>=10?'0'+(n/10)%10:' ';
    p[2]='0'+n%10;
}
static void monitor_draw(unsigned full){
    if(!monitor_on)return;
    unsigned cpu=plat_cpu_pct();
    if(cpu>monitor_peak)monitor_peak=cpu;
    uint32_t now=plat_ms(),dt=now-monitor_time;
    if(dt>=1000){
        monitor_fps=((iris_frames-monitor_draws)*1000u+dt/2)/dt;
        monitor_draws=iris_frames;
        monitor_time=now;
    }else if(!full)return;
    char a[]="DSP 000%   MAX 000%";
    char b[]="XRUN 000   FPS 000";
    monitor_number(a+4,cpu);monitor_number(a+15,monitor_peak);
    monitor_number(b+5,plat_xruns());monitor_number(b+15,monitor_fps);
    cv_begin(240,32,BAR_COLOR);
    cv_text(8,2,&FONT_XS,a,TEXT);
    cv_text(8,17,&FONT_XS,b,plat_xruns()?TEXT:DIM);
    cv_text(172,2,&FONT_XS,"EDIT",TEXT);
    cv_text(172,17,&FONT_XS,"HIDE",DIM);
    cv_blit(0,208);
}
