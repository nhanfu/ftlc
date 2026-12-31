#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %ld %d\n",-1>>31,-1L>>63,(-5)>>1);int x=-7;printf("%d %d %u\n",x>>1,x/2,(unsigned)x>>28);long y=x;printf("%ld %lu\n",y>>1,(unsigned long)y>>60);
return 0;}
