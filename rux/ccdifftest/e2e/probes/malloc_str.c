#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct N{int v;struct N*n;};
int main(void){
struct N*h=0; for(int i=0;i<5;i++){struct N*n=malloc(sizeof*n);n->v=i*i;n->n=h;h=n;} int s=0; while(h){struct N*t=h->n;s=s*7+h->v;free(h);h=t;} printf("%d\n",s);
return 0;}
