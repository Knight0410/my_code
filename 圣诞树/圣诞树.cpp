#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<windows.h>
#include<mmsystem.h>
#pragma comment(lib, "winmm.lib")
#define W 64
#define H 30
int main(){
	mciSendString("open \"jingle bells.mp3\" alias bgm",NULL,0,NULL);
	mciSendString("setaudio bgm volume to 3000",NULL,0,NULL);
	mciSendString("play bgm repeat",NULL,0,NULL);
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
    printf("Merry Christmas\n\n");
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    system("pause");
    printf("\033[2J\033[H\033[?25l");
    const char *shades=".,-~:;=!*#$@";
    char ch[W*H];
    int color[W*H];
    float zb[W*H];
    float A=0.0f;
    int tick=0;
    const float PERSP=1.0f/3.2f;
    while(1){
        memset(ch,' ',sizeof(ch));
        memset(color,0,sizeof(color));
        for(int i=0;i<W*H;i++){
            zb[i]=0.0f;
        }
        float cosA=cosf(A);
        float sinA=sinf(A);
        for(float y=-1.20f;y<=0.85f;y+=0.022f){
            float t=(y+1.20f)/2.05f;
            float tier=fmodf(t*5.0f,1.0f); 
            float tipTaper=(t<0.12f)?(t/0.12f):1.0f;
            float baseR=0.70f*0.76f*1.10f*(0.025f+0.58f*t)*(0.90f+0.38f*tier)*tipTaper;
            float tipWave=(t<0.12f)?(0.15f+0.85f*(t/0.12f)):1.0f;
            for(float th=0;th<6.283f;th+=0.05f){
                float r=baseR*(1.10f+tipWave*sinf(6.0f*th+t*4.0f));
                float x=r*cosf(th);
                float z=r*sinf(th);
                float rx=x*cosA-z*sinA;
                float rz=x*sinA+z*cosA;
                float invZ=1.0f/(rz+3.2f);
                int sx=(int)(W*0.5f+54.0f*invZ*rx);
                int sy=(int)(H*0.53f+27.0f*PERSP*y);
                if(sx<0||sx>=W||sy<0||sy>=H){
                    continue;
                }
                int idx=sy*W+sx;
                if(invZ<=zb[idx]){
                    continue;
                }
                zb[idx]=invZ;
                float lum=(rx*0.55f-rz*0.80f-y*0.20f);
                int light=(int)((lum+0.95f)*6.0f);
                light=(light<0)? 0:((light>11)? 11:light);
                float cellY=floorf(t*90.0f);
                float cellTh=floorf(th*90.0f);
                float hash=sinf((cellY+1.0f)*127.1f+(cellTh+1.0f)*311.7f)*43758.5453f;
                float scatter=hash-floorf(hash);
                if(scatter<0.13f&&t>0.04f){
                    int b=((int)(t*32+th*4)+tick/4)%5;
                    ch[idx]=(b==0||b==1||b==2)? '$':'&';
                    color[idx]=(b==0)? 196:((b==1)? 226:((b==2)? 51:((b==3)? 33:213)));
                }
                else{
                    ch[idx]=shades[light];
                    color[idx]=(light>8)? 82:(light>4? 40:28);
                }
            }
        }
        const int centerX=W/2;
        int syStar=(int)(H*0.53f+27.0f*PERSP*(-1.36f));
        int topRow=syStar+1;
        for(int x=0;x<W;x++){
            if(topRow>=0 && topRow<H){ ch[topRow*W+x]=' '; color[topRow*W+x]=0; }
            if(topRow+1>=0 && topRow+1<H){ ch[(topRow+1)*W+x]=' '; color[(topRow+1)*W+x]=0; }
            if(topRow+2>=0 && topRow+2<H){ ch[(topRow+2)*W+x]=' '; color[(topRow+2)*W+x]=0; }
        }
        if(topRow>=0 && topRow<H){ ch[topRow*W+centerX]='!'; color[topRow*W+centerX]=82; }
        if(topRow+1>=0 && topRow+1<H){
            for(int dx=-1;dx<=1;dx++){ ch[(topRow+1)*W+centerX+dx]='!'; color[(topRow+1)*W+centerX+dx]=82; }
        }
        if(topRow+2>=0 && topRow+2<H){
            for(int dx=-2;dx<=2;dx++){ ch[(topRow+2)*W+centerX+dx]='!'; color[(topRow+2)*W+centerX+dx]=82; }
        }
        if(syStar>1&&syStar<H-1){
            ch[syStar*W+W/2]='*';
            color[syStar*W+W/2]=226;
            ch[(syStar-1)*W+W/2]='|';
            color[(syStar-1)*W+W/2]=220;
            ch[syStar*W+W/2-1]='-';
            color[syStar*W+W/2-1]=220;
            ch[syStar*W+W/2+1]='-';
            color[syStar*W+W/2+1]=220;
        }
        for(int s=0;s<40;s++){
            int sx=(s*29+(int)(sinf(A+s)*3)+W)%W;
            int sy=(s*7+tick/2)%H;
            if(ch[sy*W+sx]==' '){
                ch[sy*W+sx]=(s&1)? '*':'.';
                color[sy*W+sx]=255;
            }
        }
        const int trunkTop=H-6;
        for(int row=trunkTop;row<H-1;row++){
            for(int dx=-3;dx<=3;dx++){
                int x=centerX+dx;
                ch[row*W+x]='#';
                color[row*W+x]=130; 
            }
        }
        printf("\033[H");
        for(int j=0;j<H;j++){
            printf("\033[0m\033[2K");
            for(int i=0;i<W;i++){
                if(color[j*W+i]){
                    printf("\033[38;5;%dm%c",color[j*W+i],ch[j*W+i]);
                }
                else{
                    putchar(' ');
                }
            }
            if(j<H-1) putchar('\n');
        }
        fflush(stdout);
        A+=0.08f;
        tick++;
        Sleep(20);
    }
}
