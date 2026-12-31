#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct T{int v[3];char c;}g[3]={{{1}},{{2},3},{{0},9}};
int main(void){
g[1].v[2]=5;g[0]=g[1];g[1].v[2]++;printf("%d %d %d\n",g[0].v[2],g[1].v[2],g[2].c);
return 0;}
