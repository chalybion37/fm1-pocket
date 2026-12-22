/* SPDX-License-Identifier: MPL-2.0 */
#include "woods.h"
static void forest37(unsigned t,int full){
    for(int y=0;y<240;y+=40){
        if(!full&&y==80)continue;
        cv_begin(240,40,BG);
        for(int j=0;j<40;j++){
            int v=y+j;
            if(v>=91){
                memcpy(cv_px+j*240,grovePixels+240*(v-60),480);
                if(v>=137&&v<=211){
                    int left=48+(v-137)/9;
                    for(int x=left;x<177;x++){
                        int ridge=138+(isin(5*x)+1024)/355;
                        int moss=201+(isin(3*x+42)+1024)/280;
                        if(v<ridge||v>moss+3+(x>120&&x<164?5:0))continue;
                        int h=v-ridge;
                        uint16_t c=h<6?RGB(3,35,61):h<21?RGB(1,28,51):RGB(0,20,42);
                        if(v>=moss)c=RGB(37,89,57);
                        cv_px[240*j+x]=swap16(c);
                    }
                }
            }else{
                cv_rect(0,j,240,1,RGB(6+v/6,6+v/9,32+v/2));
                if(v>60){
                    int w=v-60;
                    memcpy(cv_px+j*240,grovePixels+(v-60)*240,2*w);
                    memcpy(cv_px+j*240+240-w,grovePixels+(v-60)*240+240-w,2*w);
                }
            }
        }
        if(y<80){
            for(unsigned i=0;i<43;i++){
                int x=(i*37+t/(2+i%4))%240,h=3+(i*97)%75;
                if(h>23&&h<68&&x>43&&x<197)continue;
                int b=130+isin(t*7+i*37)/9;
                star34(x,h-y,i%8?0:b/76,RGB(b,b,b+10));
            }
            moon35(214,19-y,12);
            logo37(50,25-y,4);
        }
        if(y>=120){
            for(int k=0;k<19;k++){
                int x=49+k*7, h=15+(13*k)%32;
                for(int j=0;j<h;j+=2){
                    int w=1+j/6+(j%10)/3;
                    cv_rect(x-w,174-h+j-y,2*w,2,RGB(2,17+4*(k%3),39+6*(k%3)));
                }
            }
            blue38(82,203-y,2,0,t);
            blue38(158,209-y,2,1,t);
            for(int i=0;i<16;i++){
                int x=55+8*i,base=202+(i>8?6:0)+i%3;
                int h=3+(i*19)%9;
                cv_line(x-3,base-y,x-6,base-h-y,RGB(21,99,89));
                cv_line(x,base-y,x+3,base-h/2-y,RGB(42,171,142));
                cv_rect(x-2,base-y,7,3,RGB(18,72,71));
            }
            for(unsigned i=0;i<11;i++){
                int x=(i%2?197:35)+isin(t*3+i*23)/52;
                int j=173+isin(t*4+71*i)/40;
                int b=150+isin(t*9+i*51)/10;
                star34(x,j-y,b>195?2:1,RGB(123,b,255));
            }
        }
        cv_blit(0,y);
    }
}
void app_splash(void){
    ink=0;skyDefault35();forest37(0,1);
}
