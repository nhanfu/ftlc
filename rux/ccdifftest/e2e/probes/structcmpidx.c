#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct P{int x,y;};
int main(void){
struct P a[3]={{1,2},{3,4},{5,6}};int i=1;a[i].x+=a[i+1].y;a[i-1]=a[i];struct P*q=&a[i];q->y=q[-1].x+q[1].x;(q+1)->x=0;printf("%d %d %d %d\n",a[0].x,a[1].x,a[1].y,a[2].x);
return 0;}
