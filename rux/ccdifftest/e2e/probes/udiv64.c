#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned long a=0xffffffffffffffffUL; volatile unsigned long d=10; printf("%lu %lu %lu %lu\n",a/10,a%10,a/d,a%d); printf("%lu %lu\n",a/0x8000000000000000UL,a/7);
return 0;}
