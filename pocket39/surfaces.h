/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
/* The two mesh parameters are integer subdivisions. Angles use 256 units/turn.
 * Project once per frame; each tile consumes just the intersecting line segments. */
static const char *const figures[]={
 "01 SADDLE","02 BOWL","03 HOURGLASS","04 DOUBLE CONE","05 THROAT","06 HELICOID",
 "07 CROSSWAVE","08 TORUS","09 SPHERE","10 BELL","11 RIPPLE","12 SIDEWIND",
 "13 SINC","14 PYRAMID","15 MOBIUS","16 CONE","17 TWIN PEAKS","18 RESONATOR","19 IRIS"
};

typedef struct { int16_t x,y,depth; } Node29;
static Node29 mesh29[25][17];
static int ab29(int n){return n<0?-n:n;}
static int cos29(int a){return isin(a+64);}
static void project29(int low,int mid,int hi,unsigned phase){
    int spin=(phase>>9)&255, tilt=16+(mid>>5);
    int rot=30+isin(phase>>10)/72;
    int cr=cos29(rot),sr=isin(rot),ct=cos29(tilt),st=isin(tilt);
    int kick=low>>4, sn=mid>>4;
    for(int i=0;i<=24;i++)for(int j=0;j<=16;j++){
        int u=(i-12)*4,v=(j-8)*6;
        int a=i*256/24+spin,b=j*16,r=0;
        int x=u,y=v,z=0,h=ab29(v);
        int wave=isin(a*3+spin+b*2)*(hi>>5)/1024;
        switch(figure){
        case 0:z=(u*u-v*v)*(41+kick)/2304+sn*isin(3*u+spin)/1024;break;
        case 1:r=j*(56+kick)/16;z=j*j*(92+sn)/256-46;break;
        case 2:r=19+kick+v*v/72;z=v*11/10;break;
        case 3:r=h*(52+kick)/48;z=v*11/10;break;
        case 4:r=13+kick+h*h*h/2600;z=v*11/10;break;
        case 5:a=2*i*256/24+spin;r=j*(54+kick)/16;z=u*11/10+sn*isin(b/2)/1024;break;
        case 6:z=(isin(4*u+spin)+cos29(5*v-spin))*(16+kick)/1024;break;
        case 7:{
            int tube=16+kick/2;
            r=44+tube*cos29(b)/1024;z=tube*isin(b)/1024+sn*isin(3*a+spin)/1024;break;}
        case 8:r=(49+kick)*cos29(v*4/3)/1024;z=(61+sn)*isin(v*4/3)/1024;break;
        case 9:z=1700*(92+kick)/(1700+(u*u+v*v)*4)-37;break;
        case 10:z=(isin(u*6+spin)-isin(v*6+spin))*(14+kick)/1024;break;
        case 11:{
            int rad=11+kick+u*u/76;
            x=u*5/4;y=rad*cos29(b)/1024;z=rad*isin(b)/1024;break;}
        case 12:r=j*(59+kick)/16;z=j?(55+sn)*isin(21*j)/(j*520):64+sn;break;
        case 13:z=55+kick-(ab29(u)>h?ab29(u):h)*(94+kick)/48;break;
        case 14:{
            int half=i*128/24+spin;
            int w=v*(20+kick/2)/48;
            r=43+w*cos29(half)/1024;z=w*isin(half)/1024+sn*isin(a*2)/1024;break;}
        case 15:r=j*(55+kick)/16;z=j*(97+sn)/16-51;break;
        case 16:z=420*(76+kick)/(420+(u-24)*(u-24)+(v+18)*(v+18))+420*(76+sn)/(420+(u+24)*(u+24)+(v-18)*(v-18))-38;break;
        case 17:r=35+kick+isin(3*b+spin)*(7+sn/2)/1024;z=v*11/10;break;
        }
        if(figure!=0&&figure!=6&&figure!=9&&figure!=10&&figure!=11&&figure!=13&&figure!=16){
            x=r*cos29(a)/1024;y=r*isin(a)/1024;
        }
        z+=wave;
        int side=(x*cr-y*sr)>>10, depth=(x*sr+y*cr)>>10;
        mesh29[i][j]=(Node29){88+side,86+((depth*st-z*ct)>>10),depth};
    }
}
static void line29(Node29 a,Node29 b,int y,int edge){
    if((a.y<y&&b.y<y)||(a.y>=y+44&&b.y>=y+44))return;
    int depth=a.depth+b.depth;
    uint16_t c=depth>=0?TEXT:edge?DIM:depth< -44?shade34(9):shade34(16);
    cv_line(a.x,a.y-y,b.x,b.y-y,c);
}
static void graph29(int y){
    cv_begin(176,44,BG);
    uint16_t axis=shade34(12);
    cv_line(88,7-y,88,157-y,axis);
    cv_line(85,11-y,88,7-y,DIM);cv_line(91,11-y,88,7-y,DIM);
    for(int i=0;i<7;i++)cv_line(85,24+18*i-y,91,24+18*i-y,axis);
    for(int d=-1;d<=1;d+=2){
        cv_line(88,157-y,88+d*70,130-y,axis);
        for(int i=1;i<=5;i++)cv_line(88+d*12*i,157-i*5-y,88+d*12*i,161-i*5-y,DIM);
        for(int i=0;i<12;i++)cv_line(88+d*i*6,104+i*2-y,88+d*(i*6+2),105+i*2-y,ROW);
    }
    cv_text(94,1-y,&FONT_T,"Z",DIM);cv_text(161,122-y,&FONT_T,"X",DIM);cv_text(9,122-y,&FONT_T,"Y",DIM);
    for(int pass=0;pass<2;pass++)for(int i=0;i<=24;i++)for(int j=0;j<=16;j++){
        Node29 p=mesh29[i][j];
        if((p.depth>=0)!=pass)continue;
        if(i)line29(p,mesh29[i-1][j],y,j==0||j==16);
        if(j)line29(p,mesh29[i][j-1],y,i==0||i==24);
    }
    cv_blit(32,32+y);
}
