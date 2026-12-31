#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a;static int b[1000];double d;struct{int x,y;}s;
int main(void){
printf("%d %d %g %d\n",a,b[3],d,s.y); b[7]=3; printf("%d\n",b[7]);
return 0;}
