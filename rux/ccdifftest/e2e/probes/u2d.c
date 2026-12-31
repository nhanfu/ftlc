#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned long a=0xffffffffffffffffUL; volatile unsigned long b=0x8000000000000401UL; printf("%.0f %.0f %.0f\n",(double)a,(double)b,(double)(float)b); volatile double d=1.8e19; printf("%lu %u\n",(unsigned long)d,(unsigned)4e9); volatile float f=3e9f; printf("%u %ld\n",(unsigned)f,(long)f);
return 0;}
