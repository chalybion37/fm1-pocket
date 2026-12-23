/* SPDX-License-Identifier: MPL-2.0 */
/* USB MIDI channel 16 CC 102..110. Receive only on the calendar page.
 * The render callback queues a single validated UTC second count. */
static PocketWord clock39,armed39;
static unsigned part39;
static uint8_t fields39[8];
static uint32_t first39;
static void usbClock39(uint32_t msg){
    if(!get_word(&armed39)){part39=0;return;}
    if(((msg>>8)&255)!=0xbf)return;
    unsigned cc=(msg>>16)&255,v=msg>>24;
    if(cc==102){part39=0;first39=plat_ms();}
    if(cc!=102+part39||v>127||plat_ms()-first39>1500){part39=0;return;}
    if(part39<8){fields39[part39++]=v;return;}
    part39=0;
    unsigned sum=0;
    for(int i=0;i<8;i++)sum+=fields39[i]*(i+1);
    if((sum&127)!=v||fields39[0]!=80||fields39[1]!=75)return;
    int y=fields39[2],m=fields39[3],d=fields39[4],h=fields39[5],min=fields39[6],s=fields39[7];
    if(y>99||m<1||m>12||d<1||d>days35(2000+y,m)||h>23||min>59||s>59)return;
    unsigned day=y*365+(y+3)/4+d-1;
    for(int k=1;k<m;k++)day+=days35(2000+y,k);
    set_word(&clock39,1u+day*86400u+h*3600u+min*60u+s);
}
static void timePanel39(void){
    set_word(&armed39,project_page==2);
    unsigned stamp=take_word(&clock39);
    if(!stamp||project_page!=2)return;
    --stamp;
    skySet35(stamp/86400u,(stamp/3600u)%24);
    epoch35-=(stamp%3600u)*1000u;
    moonLink39=1;followMoon39();status="USB SET   MOON LOCK";redraw=1;
}
