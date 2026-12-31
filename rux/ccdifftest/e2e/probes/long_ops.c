#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
long a=0x123456789abcdefL,b=-0x1234567L; printf("%ld %ld %ld %lx %lx\n",a+b,a/b,a%b,a^b,a&~b); printf("%lx\n",(unsigned long)a*0x9e3779b97f4a7c15UL); unsigned h=2166136261u; for(int i=0;i<5;i++)h=(h^i)*16777619u; printf("%u\n",h); printf("%d\n",(int)(a>>4)); printf("%lx\n",(a>>60)|((unsigned long)a<<4));
return 0;}
