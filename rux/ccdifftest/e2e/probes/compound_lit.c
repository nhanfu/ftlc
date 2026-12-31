#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct P{int x,y;};
int main(void){
struct P*q=&(struct P){1,2}; int*a=(int[]){3,4,5}; printf("%d %d\n",q->x+q->y,a[2]);
return 0;}
