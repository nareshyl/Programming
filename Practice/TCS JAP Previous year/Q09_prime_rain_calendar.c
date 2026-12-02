/*
Calendar interpretation follows the statement:
rain occurs r days after the starting date when r is prime and the
resulting month is prime (2,3,5,7,11). We seek the first such r whose
weekday is the requested weekday. If it is <= n print Yes r; otherwise
print No r. If no future qualifying offset can have that weekday, print No 0.

Uses deterministic Miller-Rabin for unsigned 64-bit integers and Gregorian
calendar date stepping. For extremely large n, scanning every offset can
still be slow; the supplied document's exponent formatting is garbled.
*/
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

static uint64_t modmul(uint64_t a,uint64_t b,uint64_t m){
    return (uint64_t)((__uint128_t)a*b%m);
}
static uint64_t modpow(uint64_t a,uint64_t d,uint64_t m){
    uint64_t r=1;
    while(d){if(d&1)r=modmul(r,a,m);a=modmul(a,a,m);d>>=1;}
    return r;
}
static int isprime(uint64_t n){
    if(n<2)return 0;
    const uint32_t small[]={2,3,5,7,11,13,17,19,23,29,31,37};
    for(int i=0;i<12;i++){if(n==small[i])return 1;if(n%small[i]==0)return 0;}
    uint64_t d=n-1,s=0;while(!(d&1)){d>>=1;s++;}
    const uint64_t bases[]={2,325,9375,28178,450775,9780504,1795265022};
    for(int i=0;i<7;i++){
        uint64_t a=bases[i]%n;if(!a)continue;
        uint64_t x=modpow(a,d,n);
        if(x==1||x==n-1)continue;
        int composite=1;
        for(uint64_t j=1;j<s;j++){x=modmul(x,x,n);if(x==n-1){composite=0;break;}}
        if(composite)return 0;
    }
    return 1;
}
static int leap(int y){return y%400==0||(y%4==0&&y%100!=0);}
static int mdays(int y,int m){
    static const int d[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    return d[m]+(m==2&&leap(y));
}
static int prime_month(int m){return m==2||m==3||m==5||m==7||m==11;}
static void nextday(int *y,int *m,int *d){
    if(++*d>mdays(*y,*m)){*d=1;if(++*m>12){*m=1;++*y;}}
}
int main(void){
    int y,m,d;char dow[8];uint64_t n;
    if(scanf("%4d%2d%2d %7s %" SCNu64,&y,&m,&d,dow,&n)!=5)return 0;
    const char *days[]={"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    int target=-1;for(int i=0;i<7;i++)if(strcmp(dow,days[i])==0)target=i;
    if(target<0)return 0;

    /* Determine weekday of starting date using a Gregorian Zeller-style
       conversion; 0=Sunday. */
    int yy=y,mm=m;
    if(mm<3){mm+=12;--yy;}
    int K=yy%100,J=yy/100;
    int h=(d+(13*(mm+1))/5+K+K/4+J/4+5*J)%7; /* 0=Saturday */
    int weekday=(h+6)%7; /* convert to Sunday=0 */
    int wanted=(target-weekday+7)%7;

    if(wanted==0){
        /* Prime offsets divisible by 7: only r=7 can qualify. */
        if(7>0){
            int ty=y,tm=m,td=d,w=weekday;
            for(int r=1;r<=7;r++){nextday(&ty,&tm,&td);w=(w+1)%7;}
            if(prime_month(tm)&&target==w){
                if(7<=n)puts("Yes 7");else puts("No 7");
                return 0;
            }
        }
        puts("No 0");return 0;
    }

    int cy=y,cm=m,cd=d,cw=weekday;
    uint64_t found=0;
    /* Candidate offsets have the requested weekday residue modulo 7. */
    uint64_t r=(uint64_t)wanted;
    if(r==0)r=7;
    for(;r<=n || !found;r+=7){
        /* Advance calendar by 7 days from the previous candidate offset. */
        if(r==(uint64_t)wanted){
            for(uint64_t z=1;z<=r;z++){nextday(&cy,&cm,&cd);cw=(cw+1)%7;}
        }else{
            for(int z=0;z<7;z++){nextday(&cy,&cm,&cd);cw=(cw+1)%7;}
        }
        if(isprime(r)&&prime_month(cm)){found=r;break;}
        if(r>UINT64_MAX-7)break;
        /* Avoid unbounded search in pathological inputs. */
        if(r>n+10000000ULL)break;
    }
    if(!found){puts("No 0");return 0;}
    if(found<=n)printf("Yes %" PRIu64 "\n",found);
    else printf("No %" PRIu64 "\n",found);
    return 0;
}
