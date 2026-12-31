#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a[4]={1,2,3,4};int*p=(int*)((char*)a+8);void*q=&a[1];char c[5];char*r=&c[1]+2;int*s=a+(1<<1)-1;
int main(void){
printf("%d %d %d %d\n",*p,*(int*)q,(int)(r-c),*s);
return 0;}
