#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct P{int x,y;}s[3]={{1,2},{3,4},{5,6}};int*q=&s[1].y;struct P*r=&s[2];
int main(void){
printf("%d %d %d\n",*q,r->y,(int)(q-&s[0].x));
return 0;}
