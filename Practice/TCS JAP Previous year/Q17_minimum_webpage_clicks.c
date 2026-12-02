#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 105
int main(void){
    int n, adj[MAXN][MAXN]={0}, start, target;
    char line[4096];
    if(!fgets(line,sizeof line,stdin))return 0;
    if(sscanf(line,"%d",&n)!=1 || n<=0 || n>=MAXN)return 0;
    for(int i=1;i<=n;i++){
        if(!fgets(line,sizeof line,stdin))return 0;
        char *p=line; int v;
        while(1){
            while(*p==' '||*p=='\t')p++;
            if(*p=='\0'||*p=='\n'||*p=='\r')break;
            char *end; long x=strtol(p,&end,10);
            if(end==p)break;
            v=(int)x; if(v>=1&&v<=n)adj[i][v]=1;
            p=end;
        }
    }
    if(!fgets(line,sizeof line,stdin) || sscanf(line,"%d%d",&start,&target)!=2)return 0;
    int dist[MAXN],q[MAXN],head=0,tail=0;
    for(int i=1;i<=n;i++)dist[i]=-1;
    if(start<1||start>n||target<1||target>n){puts("-1");return 0;}
    dist[start]=0;q[tail++]=start;
    while(head<tail){
        int u=q[head++];
        if(u==target)break;
        for(int v=1;v<=n;v++)if(adj[u][v]&&dist[v]==-1){
            dist[v]=dist[u]+1;q[tail++]=v;
        }
    }
    printf("%d\n",dist[target]);
    return 0;
}