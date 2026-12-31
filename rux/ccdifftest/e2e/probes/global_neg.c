#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a=-(unsigned char)1;short b[]={-(char)3};long c=-(unsigned short)2;unsigned char d=-1;
int main(void){
printf("%d %d %ld %d\n",a,b[0],c,d);
return 0;}
