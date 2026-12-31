#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct S{int a,b,c,d,e;};int g(struct S s,int k){s.a*=k;return s.a+s.e;}
int main(void){
struct S s={1,2,3,4,5};int(*f)(struct S,int)=g;printf("%d\n",f(s,2));printf("%d\n",s.a);
return 0;}
