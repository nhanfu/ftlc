#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
unsigned long x=0xfffffffffffffff0UL;
int main(void){
unsigned long a=x;printf("%d %d %d %d\n",a>0xffffffffUL,a<0x80000000UL,a==0xfffffffffffffff0UL,a>=0x7fffffffffffffffUL);printf("%lx %lx %lx\n",a+0x80000000UL,a&0xffffffff00000000UL,a|0x8000000000000000UL);printf("%lx %lx\n",a*0x100000001UL,a-0xffffffff80000000UL);x=0xdeadbeefcafebabeUL;printf("%lx\n",x);unsigned*q=(unsigned*)&x;*q=0xffffffff;printf("%lx\n",x);
return 0;}
