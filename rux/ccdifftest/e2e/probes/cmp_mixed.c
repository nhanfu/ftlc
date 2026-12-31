#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int i=-1; unsigned u=1; long l=-1; unsigned char c=255; signed char s=-1; printf("%d %d %d %d %d %d\n",i<u,l<u,c==s,c==(unsigned char)s,s<c,i<(unsigned long)0); short a=-1; unsigned short b=65535; printf("%d %d\n",a==b,(unsigned short)a==b);
return 0;}
