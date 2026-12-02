/*
College allocation:
1) Sort students by percentage descending, then numeric student ID ascending.
2) Round 1: each student tries choice 1, then 2, then 3; admit to first
   college with an available seat.
3) Round 2: process remaining students in the same ranking order; admit
   to the college with the most vacant seats (tie -> lowest college ID).
4) Print colleges with students in descending cutoff order; empty colleges
   last as "C-x n/a".

Input records are read as comma-separated lines:
Student-1,97.05,C-1,C-3,C-2
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXC 25
#define MAXST 10000
typedef struct { int id, choice[3], admitted; double pct; } Student;
static Student st[MAXST];
static int cmpStudent(const void *aa,const void *bb){
    const Student *a=aa,*b=bb;
    if(a->pct>b->pct)return -1;
    if(a->pct<b->pct)return 1;
    return (a->id>b->id)-(a->id<b->id);
}
static int parse_num(const char *s){
    while(*s && !isdigit((unsigned char)*s))s++;
    return atoi(s);
}
int main(void){
    int C,N,seats[MAXC],vac[MAXC],count[MAXC]={0};
    double cutoff[MAXC]={0};
    if(scanf("%d%d",&C,&N)!=2||C<1||C>MAXC||N<1||N>MAXST)return 0;
    for(int i=0;i<C;i++){scanf("%d",&seats[i]);vac[i]=seats[i];}
    int ch;while((ch=getchar())!='\n'&&ch!=EOF){}
    char line[256];
    for(int i=0;i<N;i++){
        if(!fgets(line,sizeof line,stdin))return 0;
        char *tok=strtok(line,",");
        if(!tok){i--;continue;}
        st[i].id=parse_num(tok);
        tok=strtok(NULL,",");st[i].pct=tok?atof(tok):0.0;
        for(int j=0;j<3;j++){tok=strtok(NULL,",");st[i].choice[j]=tok?parse_num(tok):0;}
        st[i].admitted=-1;
    }
    qsort(st,N,sizeof(Student),cmpStudent);

    for(int i=0;i<N;i++){
        for(int j=0;j<3;j++){
            int c=st[i].choice[j]-1;
            if(c>=0&&c<C&&vac[c]>0){
                st[i].admitted=c;vac[c]--;count[c]++;
                if(count[c]==1||st[i].pct<cutoff[c])cutoff[c]=st[i].pct;
                break;
            }
        }
    }

    for(int i=0;i<N;i++)if(st[i].admitted<0){
        int best=-1;
        for(int c=0;c<C;c++)
            if(vac[c]>0&&(best<0||vac[c]>vac[best]||(vac[c]==vac[best]&&c<best)))
                best=c;
        if(best>=0){
            st[i].admitted=best;vac[best]--;count[best]++;
            if(count[best]==1||st[i].pct<cutoff[best])cutoff[best]=st[i].pct;
        }
    }

    int order[MAXC],used=0;
    for(int c=0;c<C;c++)if(count[c]>0)order[used++]=c;
    for(int i=0;i<used;i++)for(int j=i+1;j<used;j++){
        int a=order[i],b=order[j];
        if(cutoff[b]>cutoff[a]||(cutoff[b]==cutoff[a]&&b<a)){
            order[i]=b;order[j]=a;
        }
    }
    for(int i=0;i<used;i++)printf("C-%d %.2f\n",order[i]+1,cutoff[order[i]]);
    for(int c=0;c<C;c++)if(count[c]==0)printf("C-%d n/a\n",c+1);
    return 0;
}
