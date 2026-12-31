#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int x=-1; printf("%u %lu %ld %d %d\n",(unsigned)x,(unsigned long)x,(long)(unsigned)x,(unsigned char)x,(signed char)200); printf("%d %d\n",(int)3.99,(int)-3.99); printf("%d %d\n",(short)70000,(unsigned short)-1); printf("%d\n",(char)(int)300.7); unsigned char u=(unsigned char)(x>>4); printf("%d\n",u); printf("%ld\n",(long)(int)4294967295L);
return 0;}
