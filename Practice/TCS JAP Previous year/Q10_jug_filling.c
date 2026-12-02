#include <stdio.h>
#include <stdlib.h>
#define MAXN 10
int n,L,c[MAXN],cur[MAXN],best[MAXN],bestD=-1,bestU=1000000;
int cmp(const void*a,const void*b){return *(const int*)a-*(const int*)b;}
void dfs(int i,int rem,int distinct,int uses){
    if(i==n){
        if(rem==0&&(distinct>bestD||(distinct==bestD&&uses<bestU))){
            bestD=distinct;bestU=uses;
            for(int j=0;j<n;j++)best[j]=cur[j];
        }return;
    }
    if(distinct+n-i<bestD)return;
    for(int x=rem/c[i];x>=0;x--){
        cur[i]=x;dfs(i+1,rem-x*c[i],distinct+(x>0),uses+x);
    }
    cur[i]=0;
}
int main(void){
    scanf("%d",&n);for(int i=0;i<n;i++)scanf("%d",&c[i]);scanf("%d",&L);
    qsort(c,n,sizeof(int),cmp);dfs(0,L,0,0);
    if(bestD<0){puts("No solution exists");return 0;}
    int first=1;
    for(int i=0;i<n;i++)if(best[i]){if(!first)putchar(' ');printf("%d",c[i]);first=0;}
    putchar('\n');first=1;
    for(int i=0;i<n;i++)if(best[i]){if(!first)putchar(' ');printf("%d",best[i]);first=0;}
    putchar('\n');return 0;
}
