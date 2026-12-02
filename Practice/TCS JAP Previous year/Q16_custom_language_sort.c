#include <stdio.h>
#include <string.h>
#include <ctype.h>
int main(void){
    char seq[205], input[205], out[205];
    if(!fgets(seq,sizeof seq,stdin) || !fgets(input,sizeof input,stdin))return 0;
    seq[strcspn(seq,"\r\n")]=0; input[strcspn(input,"\r\n")]=0;
    int rank[256]; for(int i=0;i<256;i++)rank[i]=-1;
    for(int i=0;seq[i];i++){
        unsigned char c=(unsigned char)tolower((unsigned char)seq[i]);
        if(rank[c]!=-1){puts("New Language Error");return 0;}
        rank[c]=i;
    }
    int slots[205], count=0;
    char chars[205]; int len=(int)strlen(input);
    for(int i=0;i<len;i++){
        if(input[i]==' '){slots[i]=0;continue;}
        unsigned char c=(unsigned char)tolower((unsigned char)input[i]);
        if(rank[c]>=0){slots[i]=1;chars[count++]=input[i];}
        else slots[i]=0;
    }
    for(int i=1;i<count;i++){
        char v=chars[i]; int j=i;
        while(j>0 && rank[(unsigned char)tolower((unsigned char)chars[j-1])] >
                     rank[(unsigned char)tolower((unsigned char)v)]){
            chars[j]=chars[j-1];j--;
        }
        chars[j]=v;
    }
    int p=0;
    for(int i=0;i<len;i++){
        if(input[i]==' ') out[i]=' ';
        else if(slots[i]) out[i]=chars[p++];
        else out[i]=0;
    }
    /* Compact retained characters and preserve original spaces in place. */
    int w=0;
    for(int i=0;i<len;i++){
        if(input[i]==' ') out[w++]=' ';
        else if(slots[i]) out[w++]=out[i];
    }
    out[w]=0; puts(out);
    return 0;
}