/*
Assumption-based implementation only.
Assumes priest moves one cell per tick; snake bodies move one cell in the
direction from head/start to tail/end; matrix edges wrap. Collision is
checked against the current snake occupancy before snake movement.
The supplied examples appear inconsistent with the written direction rule.
Validate these assumptions with the instructor/platform before submission.
*/
#include <stdio.h>
#include <stdlib.h>
#define MAXN 50
#define MAXS 20
typedef struct { char name[32]; int len,r[MAXN],c[MAXN],dr,dc; } Snake;
static int wrap(int x,int n){ if(x<1)return n; if(x>n)return 1; return x; }
int main(void){
    int n,m; Snake s[MAXS]; char dir[16];
    if(scanf("%d%d",&n,&m)!=2||n<1||n>=MAXN||m<0||m>=MAXS)return 0;
    for(int i=0;i<m;i++){
        int r1,c1,r2,c2;
        scanf("%31s %d,%d %d,%d",s[i].name,&r1,&c1,&r2,&c2);
        s[i].dr=(r2>r1)?1:(r2<r1?-1:0);
        s[i].dc=(c2>c1)?1:(c2<c1?-1:0);
        int r=r1,c=c1,len=0;
        while(len<n){
            s[i].r[len]=r;s[i].c[len]=c;len++;
            if(r==r2&&c==c2)break;
            if(r!=r2)r+=s[i].dr;
            if(c!=c2)c+=s[i].dc;
        }
        s[i].len=len;
    }
    scanf("%15s",dir);
    char d=dir[0];int row=1,col=1,dr=0,dc=0;
    if(d=='W'||d=='w'){row=atoi(dir+1);col=1;dc=1;}
    else if(d=='E'||d=='e'){row=atoi(dir+1);col=n;dc=-1;}
    else if(d=='N'||d=='n'){row=1;col=atoi(dir+1);dr=1;}
    else if(d=='S'||d=='s'){row=n;col=atoi(dir+1);dr=-1;}
    for(int step=0;step<n;step++){
        row+=dr;col+=dc;
        if(row<1||row>n||col<1||col>n){puts("NIRVANA");return 0;}
        for(int i=0;i<m;i++)for(int j=0;j<s[i].len;j++)
            if(s[i].r[j]==row&&s[i].c[j]==col){
                printf("%s %d,%d\n",s[i].name,row,col);return 0;
            }
        for(int i=0;i<m;i++){
            for(int j=s[i].len-1;j>0;j--){s[i].r[j]=s[i].r[j-1];s[i].c[j]=s[i].c[j-1];}
            s[i].r[0]=wrap(s[i].r[0]+s[i].dr,n);
            s[i].c[0]=wrap(s[i].c[0]+s[i].dc,n);
        }
    }
    puts("NIRVANA");return 0;
}
