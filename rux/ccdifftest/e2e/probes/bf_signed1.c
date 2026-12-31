#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{int a:1;unsigned b:1;int c:3;};
int main(void){
struct B b={-1,1,3};printf("%d %d %d\n",b.a,b.b,b.c);b.a=0;b.c=5;printf("%d %d\n",b.a,b.c);struct B*p=&b;p->b=~p->b;printf("%d\n",p->b);p->c+=2;p->c<<=1;printf("%d\n",p->c);
return 0;}
