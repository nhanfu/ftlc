#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned x=0x12345678;for(int i=1;i<32;i+=5)printf("%x ",x<<i|x>>(32-i));unsigned long y=0x123456789abcdefUL;for(int i=1;i<64;i+=13)printf("%lx ",(y>>i)|(y<<(64-i)));puts("");unsigned char b=0x81;printf("%x\n",(unsigned char)(b<<1|b>>7));
return 0;}
