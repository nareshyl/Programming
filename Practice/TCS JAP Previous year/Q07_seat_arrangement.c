#include <stdio.h>
int main(void){
    int n,k=0;char s[100001];
    scanf("%d",&n);scanf("%100000s",s);
    for(int i=0;i<n;i++)if(s[i]=='O')k++;
    if(k==0){puts("00");return 0;}
    int cur=0;for(int i=0;i<k;i++)if(s[i]=='O')cur++;
    int best=cur,ways=1;
    for(int i=k;i<n;i++){
        if(s[i-k]=='O')cur--;
        if(s[i]=='O')cur++;
        if(cur>best){best=cur;ways=1;}
        else if(cur==best)ways++;
    }
    int moves=k-best;
    if(moves==0)puts("00");else printf("%d %d\n",moves,ways);
    return 0;
}
