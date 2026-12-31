#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int x=5;
int main(void){
int c=x;printf("%d %u %ld %lu\n",-100>>c,0x80000000u>>c,1L<<(c+30),~0UL>>c);unsigned char sc=3;printf("%d\n",1<<sc);long lc=4;printf("%d\n",1<<lc);unsigned long uc=5;printf("%d\n",(int)(256>>uc));
return 0;}
