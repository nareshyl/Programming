#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    char tok[100][32];
    int jump[101]={0}, type[101]={0};
    for(int i=0;i<100;i++) {
        if(scanf("%31s",tok[i])!=1) return 0;
        int row=i/10, col=i%10;
        int sq;
        if(row%2==0) sq=100-row*10-col;
        else sq=91-row*10+col;
        if(strcmp(tok[i],"Start")==0) sq=1;
        if(strcmp(tok[i],"End")==0) sq=100;
        if(tok[i][0]=='S' || tok[i][0]=='L') {
            char *lp=strchr(tok[i],'(');
            int dest=lp?atoi(lp+1):0;
            if(sq>=1 && sq<=100){jump[sq]=dest; type[sq]=(tok[i][0]=='S'?1:2);}
        }
    }
    int pos=1, snakes=0, ladders=0, die, reached=0;
    while(scanf("%d",&die)==1) {
        if(pos==100) break;
        if(pos+die>100) continue;
        pos+=die;
        if(type[pos]==1){snakes++;pos=jump[pos];}
        else if(type[pos]==2){ladders++;pos=jump[pos];}
        if(pos==100){reached=1;break;}
    }
    if(reached) printf("Possible %d %d\n",snakes,ladders);
    else printf("Not possible %d %d %d\n",snakes,ladders,pos);
    return 0;
}