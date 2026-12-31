#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct N{int v;struct N*n;};
int main(void){
struct N c={3,0},b={2,&c},a={1,&b}; int s=0; for(struct N*p=&a;p;p=p->n)s=s*10+p->v; printf("%d %d\n",s,a.n->n->v); a.n->n->v+=5; printf("%d\n",c.v); struct N x; x=a; x.v=9; printf("%d %d\n",a.v,x.n->v); a=*a.n; printf("%d\n",a.v);
return 0;}
