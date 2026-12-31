#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
volatile int v=3; v+=v; register int r=v*2; printf("%d %d\n",v,r); const volatile int cv=5; printf("%d\n",cv+cv);
return 0;}
