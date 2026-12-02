#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
uint64_t gcd64(uint64_t a,uint64_t b){while(b){uint64_t t=a%b;a=b;b=t;}return a;}
int prime(uint64_t n){
    if(n<2)return 0;
    for(uint64_t d=2;d*d<=n && d<=1000000;d++) if(n%d==0)return 0;
    return 1;
}
int main(void){
    int n; if(scanf("%d",&n)!=1 || n<2 || n>10)return 0;
    uint64_t a[11],q=UINT64_MAX;
    for(int i=0;i<n;i++){scanf("%" SCNu64,&a[i]);if(a[i]<q)q=a[i];}
    uint64_t step=1;
    for(int i=0;i<n;i++) if(a[i]!=q){
        uint64_t g=gcd64(step,a[i]);
        if(step/g > UINT64_MAX/a[i]){puts("None");return 0;}
        step=(step/g)*a[i];
    }
    if(step==0 || step>10000000000ULL){puts("None");return 0;}
    uint64_t start=q;
    uint64_t k=1;
    while(k <= 10000000000ULL/step){
        uint64_t p=q+k*step;
        if(p>10000000000ULL)break;
        if(prime(p)){printf("%" PRIu64 "\n",p);return 0;}
        k++;
    }
    puts("None");
    return 0;
}