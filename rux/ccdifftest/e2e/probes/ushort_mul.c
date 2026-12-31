#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned short a=300,b=200;printf("%d %u\n",a*b,(unsigned)a*b);unsigned char c=255;c*=c;printf("%d\n",c);short s=-32768;s=-s;printf("%d\n",s);s--;printf("%d\n",s);
return 0;}
