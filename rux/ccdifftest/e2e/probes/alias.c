#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct S{int a,b;};int f(int*a,int*b){*a=5;*b=6;return*a;}int g(struct S*s,int*p){s->b=3;*p=8;return s->b+s->a;}
int main(void){
int x=1;printf("%d %d\n",f(&x,&x),x);struct S s={1,2};printf("%d\n",g(&s,&s.b));
return 0;}
