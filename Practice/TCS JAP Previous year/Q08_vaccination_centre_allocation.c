#include <stdio.h>
int main(void){
    int m1,m2,n,v[1000],total=0;
    scanf("%d%d%d",&m1,&m2,&n);
    for(int i=0;i<n;i++){scanf("%d",&v[i]);total+=v[i];}
    static unsigned char dp[100001];
    dp[0]=1;
    for(int i=0;i<n;i++)
        for(int s=total;s>=v[i];s--)
            if(dp[s-v[i]])dp[s]=1;
    int ans=2147483647;
    for(int s=0;s<=total;s++)if(dp[s]){
        int a=s*m1,b=(total-s)*m2,t=a>b?a:b;
        if(t<ans)ans=t;
    }
    printf("%d\n",ans);return 0;
}
