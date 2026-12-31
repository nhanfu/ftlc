#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned a:3;unsigned long b:3;};
int main(void){
struct B b={7,7}; printf("%d %d\n",b.a-8<0,b.a>-1); printf("%d\n",(b.a<<29)>>29); long r=b.a-8; printf("%ld\n",r); printf("%ld\n",(long)(b.b-8)); double d=b.a-8; printf("%g\n",d);
return 0;}
