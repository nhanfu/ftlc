#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct S{int a,b,c;};struct S sw(struct S x){struct S r={x.c,x.b,x.a};return r;}
int main(void){
struct S s={1,2,3}; s=sw(s); printf("%d%d%d\n",s.a,s.b,s.c); struct S*p=&s; *p=sw(*p); printf("%d%d%d\n",s.a,s.b,s.c);
return 0;}
