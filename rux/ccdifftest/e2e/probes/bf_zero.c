#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned a:3;unsigned:0;unsigned b:5;unsigned char c:2;};
int main(void){
struct B b={1,2,3}; printf("%d %d\n",(int)sizeof b,b.a+b.b+b.c);
return 0;}
