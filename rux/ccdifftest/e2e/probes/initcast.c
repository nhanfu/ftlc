#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a=(unsigned char)300;int b=(signed char)200+(short)70000;int c=(int)3000000000u;unsigned d=(unsigned)-1;static int k=1;int e=(char)(1?300:2);
int main(void){
printf("%d %d %d %u %d\n",a,b,c,d,e);
return 0;}
