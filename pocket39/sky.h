/* SPDX-License-Identifier: MPL-2.0 */
static int isin(unsigned);
static int year35,month35,day35,hour35,phase35,cos35,pct35;
static uint32_t epoch35,last35;
static int days35(int y,int m){
    static const uint8_t n[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return n[m-1]+(m==2&&y%4==0);
}
static int serial35(void){
    int y=year35-2000,d=365*y+(y+3)/4+day35-1;
    for(int m=1;m<month35;m++)d+=days35(year35,m);
    return d;
}
/* Mean elements in 1/100000 degree, split multiplication to stay in int32. */
#define TURN35 36000000
static int angle35(int base,int rate,int days){
    int a=(rate*(days/100)%TURN35);
    a=(a*10%TURN35)*10%TURN35;
    return (base+a+rate*(days%100)+rate*(hour35-12)/24+TURN35)%TURN35;
}
static int sin35(int a){
    int t=(a%TURN35+TURN35)%TURN35;
    int k=t/140625,r=t%140625;
    return isin(k)+(isin(k+1)-isin(k))*r/140625;
}
/* Truncated lunar phase series, Meeus ch. 48. J2000 noon epoch. */
static void lunar35(void){
    int d=serial35(),D=angle35(29785019,1219075,d),M=angle35(35752911,98560,d),L=angle35(13496340,1306499,d);
    int c=628900*sin35(L)-210000*sin35(M)+127400*sin35(2*D-L)+65800*sin35(2*D)+21400*sin35(2*L)+11000*sin35(D);
    phase35=(D+c/1024+TURN35)%TURN35;
    cos35=sin35(phase35+9000000);
    pct35=((1024-cos35)*100+1024)/2048;
}
static void skySet35(int d,int hr){
    year35=2000;month35=1;
    while(d>=365+(year35%4==0)){d-=365+(year35%4==0);year35++;}
    while(d>=days35(year35,month35)){d-=days35(year35,month35);month35++;}
    day35=d+1;hour35=hr;epoch35=plat_ms();lunar35();
}
static void skyDefault35(void){
    year35=2026;month35=12;day35=14;hour35=12;epoch35=plat_ms();lunar35();
}
static int advance35(uint32_t now){
    unsigned hours=(now-epoch35)/3600000u;
    if(!hours)return 0;
    uint32_t anchor=epoch35+hours*3600000u;
    int h=hour35+(int)hours,d=serial35()+h/24;
    if(d>=36525)skySet35(36524,23);else skySet35(d,h%24);
    epoch35=anchor;return 1;
}
static void moon35(int x,int y,int r){
    for(int j=-r;j<=r;j++){
        int w=0;
        while((w+1)*(w+1)+j*j<=r*r)w++;
        cv_rect(x-w,y+j,2*w+1,1,RGB(46,49,81));
        int len=((2*w+1)*(1024-cos35)+1024)/2048;
        if(len)cv_rect(phase35<TURN35/2?x+w+1-len:x-w,y+j,len,1,RGB(255,231,166));
    }
}
