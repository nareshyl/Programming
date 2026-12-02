#include <stdio.h>
#include <string.h>
int main(void) {
    int m,n;
    if(scanf("%d%d",&m,&n)!=2) return 0;
    char g[10][105];
    for(int r=0;r<m;r++) scanf("%104s",g[r]);
    long long coins=0, calories=0;
    for(int c=0;c<n;c++){
        int maxCoinHeight=0, hCount=0, hasGap=0, seenH=0;
        for(int r=m-1;r>=0;r--){
            char ch=g[r][c];
            if(ch=='C'){
                coins++;
                int height=m-r-1;
                if(height>maxCoinHeight) maxCoinHeight=height;
            }
        }
        if(maxCoinHeight>0) calories += 2LL*maxCoinHeight;
        /* Hurdles start at the bottom. A single uninterrupted H stack is simple.
           A zero between H sections denotes a ring opening. */
        for(int r=m-1;r>=0;r--){
            char ch=g[r][c];
            if(ch=='H'){ hCount++; seenH=1; }
            else if(ch=='0' && seenH) {
                int aboveH=0;
                for(int rr=r-1;rr>=0;rr--) if(g[rr][c]=='H'){aboveH=1;break;}
                if(aboveH) hasGap=1;
            }
        }
        if(hCount){
            if(hasGap){
                int holeHeight=0;
                for(int r=m-1;r>=0;r--){
                    if(g[r][c]=='0' && r<m-1) {
                        int below=0, above=0;
                        for(int b=r+1;b<m;b++) if(g[b][c]=='H') below++;
                        for(int a=0;a<r;a++) if(g[a][c]=='H') above++;
                        if(below && above){ holeHeight=below; break; }
                    }
                }
                calories += 2LL*(holeHeight>0?holeHeight:1);
            } else {
                int height=0;
                for(int r=m-1;r>=0 && g[r][c]=='H';r--) height++;
                calories += 2LL*height;
            }
        }
    }
    printf("%lld %lld\n",coins,calories);
    return 0;
}