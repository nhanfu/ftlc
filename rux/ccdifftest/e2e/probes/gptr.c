#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a[5]={1,2,3,4,5};int*p=a+2;int*q=&a[4];const char*s="hey"+1;const char*t[]={"x","yy"};int*pp[2]={a,&a[3]};
int main(void){
printf("%d %d %s %s %d\n",*p,*q,s,t[1],*pp[1]);
return 0;}
