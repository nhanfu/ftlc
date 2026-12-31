#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct T{int a;int b[3];double d;};struct T mk(int x){struct T t={x,{x+1,x+2,x+3},x*.5};return t;}struct C{char a,b;};struct C mc(int x){struct C c={x,x+1};return c;}struct F{float x,y;};struct F mf(float a){struct F f={a,a*2};return f;}
int main(void){
struct T t=mk(3); printf("%d %d %g %d\n",t.a,t.b[2],t.d,mk(5).b[1]); struct C c=mc(4); printf("%d %d\n",c.a,mc(9).b); struct F f=mf(2.5f); printf("%g %g\n",f.x,f.y); t=(1?mk(8):t); printf("%d\n",t.a);
return 0;}
