#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
void inc(int*p){++*p;}double sc(double a,int b){return a*b;}float hf(float a){return a/2;}unsigned char uc(int a){return a;}
int main(void){
void(*f)(int*)=inc;int x=1;f(&x);(*f)(&x);printf("%d\n",x);double(*h)(double,int)=sc;printf("%g\n",h(1.5,3));float(*q)(float)=hf;printf("%g\n",q(3));unsigned char(*u)(int)=uc;printf("%d\n",u(300));
return 0;}
