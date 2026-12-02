#include <stdio.h>
#include <string.h>
#include <ctype.h>
int main(void) {
    char s[10005], a[20005];
    if(scanf("%10004s%20004s",s,a)!=2) return 0;
    int n=(int)strlen(s), pos=0;
    for(int i=0;a[i];) {
        char ch=a[i++];
        if(ch=='R'){if(pos<n-1)pos++;}
        else if(ch=='T'){if(pos>0)pos--;}
        else if(ch=='L'){if(s[pos]<'9')s[pos]++;}
        else if(ch=='D'){if(s[pos]>'0')s[pos]--;}
        else if(ch=='S') {
            int x=0, any=0;
            while(isdigit((unsigned char)a[i])){any=1;x=x*10+(a[i++]-'0');}
            if(any && x>=1 && x<=n){char t=s[pos];s[pos]=s[x-1];s[x-1]=t;}
        }
    }
    puts(s);
    return 0;
}