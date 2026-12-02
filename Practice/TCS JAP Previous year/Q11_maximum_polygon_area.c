#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { long long x, y; } Point;
int cmp(const void *a, const void *b) {
    const Point *p=a, *q=b;
    if (p->x != q->x) return (p->x > q->x) - (p->x < q->x);
    return (p->y > q->y) - (p->y < q->y);
}
long long cross(Point o, Point a, Point b) {
    return (a.x-o.x)*(b.y-o.y) - (a.y-o.y)*(b.x-o.x);
}
int main(void) {
    int n;
    if (scanf("%d", &n)!=1 || n<1 || n>10) return 0;
    Point p[10], h[20];
    for(int i=0;i<n;i++) scanf("%lld%lld",&p[i].x,&p[i].y);
    qsort(p,n,sizeof(Point),cmp);
    if(n<=2){ puts("0"); return 0; }
    int k=0;
    for(int i=0;i<n;i++){
        while(k>=2 && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    int lower=k;
    for(int i=n-2;i>=0;i--){
        while(k>lower && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    if(k>1) k--;
    long long twice=0;
    for(int i=0;i<k;i++){
        int j=(i+1)%k;
        twice += h[i].x*h[j].y - h[j].x*h[i].y;
    }
    if(twice<0) twice=-twice;
    /* The statement's samples use integral areas. Print .5 when necessary. */
    if(twice%2==0) printf("%lld\n",twice/2);
    else printf("%lld.5\n",twice/2);
    return 0;
}