/*
Tasks are assigned in input order. At each assignment, choose the worker
with the earliest available time; ties go to the worker whose previously
completed task has the lower suffix. Initially unused workers have priority
over workers that have already completed a task at the same time, with
unused workers ordered by worker number. Completion output is sorted by
completion time then task number.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXW 10
#define MAXT 100
typedef struct { int id, available, lastTask; } Worker;
typedef struct { int worker, task, finish; } Event;
static Event ev[MAXT];
static int cmpEvent(const void *aa,const void *bb){
    const Event *a=aa,*b=bb;
    if(a->finish!=b->finish)return a->finish-b->finish;
    return a->task-b->task;
}
static int better(const Worker *a,const Worker *b){
    if(a->available!=b->available)return a->available<b->available;
    if(a->lastTask!=b->lastTask)return a->lastTask<b->lastTask;
    return a->id<b->id;
}
int main(void){
    int n,m;char name[32],type[32];int duration;
    if(scanf("%d%d",&n,&m)!=2||n<1||n>MAXW||m<1||m>MAXT)return 0;
    Worker w[MAXW];
    for(int i=0;i<n;i++){w[i].id=i+1;w[i].available=0;w[i].lastTask=0;}
    for(int task=1;task<=m;task++){
        if(scanf("%31s %31s",name,type)!=2)return 0;
        duration=0;
        if(strcmp(type,"Manual")==0)scanf("%d",&duration);
        int pick=0;
        for(int i=1;i<n;i++)if(better(&w[i],&w[pick]))pick=i;
        int start=w[pick].available;
        int finish=start+duration;
        ev[task-1]=(Event){w[pick].id,task,finish};
        w[pick].available=finish;
        w[pick].lastTask=task;
    }
    qsort(ev,m,sizeof(Event),cmpEvent);
    for(int i=0;i<m;i++)printf("W%d T%d %d\n",ev[i].worker,ev[i].task,ev[i].finish);
    return 0;
}
