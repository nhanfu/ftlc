#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct V{double a;float b;int c;};double sum(struct V v){v.a+=v.b+v.c;return v.a;}struct V add(struct V x,struct V y){struct V r={x.a+y.a,x.b+y.b,x.c+y.c};return r;}
int main(void){
struct V v={1.5,2.5f,3};printf("%g %g\n",sum(v),v.a);v=add(v,v);printf("%g %g %d\n",v.a,v.b,v.c);
return 0;}
