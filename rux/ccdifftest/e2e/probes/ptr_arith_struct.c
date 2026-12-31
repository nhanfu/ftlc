#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct P{int x;char pad[9];};
int main(void){
struct P a[4]={{1},{2},{3},{4}}; struct P*p=a,*e=a+4; int s=0; while(p<e)s=s*10+(p++)->x; printf("%d %ld\n",s,(long)(e-a)); p=e; do{--p;s-=p->x;}while(p!=a); printf("%d\n",s); p+=2; p-=1; printf("%d\n",p->x);
return 0;}
