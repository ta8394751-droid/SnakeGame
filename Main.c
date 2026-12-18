#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <debug.h>
#include <stdlib.h>
#include <unistd.h>

static char padBuf[256] __attribute__((aligned(64)));
int sx[400], sy[400], len=3, dx=1, dy=0, fx=15, fy=10, score=0;

int main(){
    SifInitRpc(0);
    SifLoadModule("rom0:SIO2MAN",0,NULL);
    SifLoadModule("rom0:PADMAN",0,NULL);
    padInit(0);
    padPortOpen(0,0,padBuf);
    init_scr();

    sx[0]=10; sy[0]=10; sx[1]=9; sy[1]=10; sx[2]=8; sy[2]=10;

    while(1){
        struct padButtonStatus b;
        if(padRead(0,0,&b)!=0){
            int pad = 0xffff ^ b.btns;
            int lx = b.ljoy_h - 128;
            int ly = b.ljoy_v - 128;
            if((pad & PAD_LEFT)  || lx < -50){ if(dx!=1){dx=-1;dy=0;} }
            if((pad & PAD_RIGHT) || lx >  50){ if(dx!=-1){dx=1;dy=0;} }
            if((pad & PAD_UP)    || ly < -50){ if(dy!=1){dx=0;dy=-1;} }
            if((pad & PAD_DOWN)  || ly >  50){ if(dy!=-1){dx=0;dy=1;} }
        }

        for(int i=len-1;i>0;i--){ sx[i]=sx[i-1]; sy[i]=sy[i-1]; }
        sx[0]+=dx; sy[0]+=dy;

        if(sx[0]<0||sx[0]>=32||sy[0]<0||sy[0]>=20){
            len=3; score=0; dx=1; dy=0; sx[0]=10; sy[0]=10; sx[1]=9; sy[1]=10; sx[2]=8; sy[2]=10;
        }
        if(sx[0]==fx && sy[0]==fy){
            len++; score+=10; fx=rand()%32; fy=rand()%20;
        }

        scr_clear();
        scr_printf("SNAKE GAME  Score: %d\n", score);
        scr_printf("Stick / D-Pad to move\n\n");
        for(int y=0;y<20;y++){
            for(int x=0;x<32;x++){
                char c='.';
                if(x==fx && y==fy) c='*';
                for(int i=0;i<len;i++) if(sx[i]==x && sy[i]==y) c = (i==0?'O':'o');
                scr_printf("%c",c);
            }
            scr_printf("\n");
        }
        usleep(180000);
    }
    return 0;
}
