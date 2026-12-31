#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned a:3;int b:4;unsigned c:11;};
int main(void){
struct B b={0}; b.a=5;b.b=-3;b.c=1000;b.a+=4;b.b--;b.c|=7; printf("%d %d %d %d\n",b.a,b.b,b.c,(int)sizeof b); b.a++; int r=(b.b=9); printf("%d %d %d\n",r,b.b,b.a); struct B c=b; c.c^=1; printf("%d %d\n",c.c,b.c);
return 0;}
