#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned a:10;unsigned b:20;unsigned c:11;unsigned short d:9;};
int main(void){
struct B b={0};b.a=0x3ff;b.b=0x12345;b.c=0x7ff;b.d=1;printf("%x %x %x %x %d\n",b.a,b.b,b.c,b.d,(int)sizeof b);b.b=0;printf("%x %x %x\n",b.a,b.c,b.d);
return 0;}
