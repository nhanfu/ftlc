#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct A{int v[2];};
int main(void){
struct A a[3]={{{1,2}},{{3,4}}}; a[2]=a[0]; a[0]=a[1]; int i=0; a[i++]=a[2]; printf("%d %d %d %d\n",i,a[0].v[1],a[1].v[0],a[2].v[0]);
return 0;}
