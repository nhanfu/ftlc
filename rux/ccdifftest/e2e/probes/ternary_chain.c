#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct S{int v;};
int main(void){
for(int i=-2;i<4;i++)printf("%s",i<0?"n":i==0?"z":i==1?"o":"p"); puts(""); int a=3; a>2?(a=10):(a=20); printf("%d\n",a); struct S x={1},y={2}; printf("%d\n",(a?x:y).v);
return 0;}
