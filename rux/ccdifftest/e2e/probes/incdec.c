#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[3]={1,2,3},*p=a; int x=*p++ + 10; int y=(*p)++; int z=*++p; int w=--*p; printf("%d %d %d %d %d%d%d\n",x,y,z,w,a[0],a[1],a[2]); char s[]="hi"; char*q=s; while(*q)*q++-=32; puts(s); long l=5; l=l++ * 2 + 0; 
return 0;}
