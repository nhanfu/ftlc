// GNU range designators [lo ... hi] = value, in static and automatic initializers and with inferred length
#include <stdio.h>
struct P{int x,y;};
static const signed char hexv[256]={[0 ... 255]=-1,['0']=0,['1']=1,['2' ... '9']=2,['a' ... 'f']=10};
static struct P ps[]={[1 ... 3]={4,5},[5]={.y=1}};
static const char*names[6]={[0 ... 4]="x",[2]="two"};
static int k(int v){return v*2;}
int main(void){int a[10]={[0 ... 3]=1,[5]=2,[7 ... 9]=k(3)};int b[]={[2 ... 4]=7,8};
int s=0;for(int i=0;i<10;i++)s=s*3+a[i];int h=0;for(int i=0;i<256;i++)h=h*31+hexv[i];
printf("%d %d %zu %d %d %d\n",s,h,sizeof b/sizeof *b,b[0]+b[1]+b[2]*10+b[5]*100,(int)(sizeof ps/sizeof *ps),ps[3].x*100+ps[5].y);
for(int i=0;i<5;i++)printf("%s ",names[i]);puts("");return 0;}
