// function pointers to and from libc: qsort, pthread_create, signal with SIG_IGN and a saved handler
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
typedef int (*op)(int,int);
static int add(int a,int b){return a+b;}static int sub(int a,int b){return a-b;}static int mul(int a,int b){return a*b;}
struct S{op f;const char*n;};static struct S tab[3]={{add,"add"},{sub,"sub"},{mul,"mul"}};
static struct S pick(int i){struct S s=i?tab[i%3]:(struct S){mul,"m0"};return s;}
static op choose(int i){return i&1?add:sub;}
static int apply(struct S s,int a,int b){return s.f(a,b);}
static void*thr(void*p){op f=(op)p;return (void*)(long)f(6,7);}
static int cmpi(const void*a,const void*b){return *(const int*)a-*(const int*)b;}
static int (*getcmp(void))(const void*,const void*){return cmpi;}
static int call2(void*ctx,int x){op*f=ctx;return (*f)(x,x);}
static void*vt[]={(void*)add,(void*)sub,0};
int main(){for(int i=0;i<4;i++){struct S s=pick(i);printf("%s=%d %d ",s.n,apply(s,10,3),choose(i)(10,3));}puts("");
op fs[3]={add,sub,mul};for(int i=0;i<3;i++)printf("%d ",fs[i](5,2));puts("");
pthread_t t;void*r;pthread_create(&t,0,thr,(void*)mul);pthread_join(t,&r);printf("%ld\n",(long)r);
int a[]={5,2,9,1};qsort(a,4,sizeof*a,getcmp());printf("%d%d%d%d\n",a[0],a[1],a[2],a[3]);
op g=add;printf("%d %d %d %d\n",call2(&g,4),((op)vt[1])(9,4),vt[0]==(void*)add,g!=sub);
void(*old)(int)=signal(SIGINT,SIG_IGN);raise(SIGINT);printf("%d %d\n",old==SIG_DFL,signal(SIGINT,old)==SIG_IGN);
unsigned long h=0;for(int i=0;i<3;i++){h=h*31+(fs[i]==add)+2*(tab[i].f==fs[i]);}printf("%lu\n",h);return 0;}
