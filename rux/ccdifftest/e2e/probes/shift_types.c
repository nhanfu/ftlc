#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned char c=200; int x=c<<4; long l=1; int s=33; printf("%d %ld %ld\n",x,l<<s,(-9L)>>s); unsigned u=0xf0000000; printf("%d %u\n",(int)u>>28,u>>28); signed char sc=-128; printf("%d\n",sc>>3);
return 0;}
