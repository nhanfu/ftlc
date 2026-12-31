#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
double a=0.0,b=-0.0; printf("%d %g %g %g\n",a==b,1/a,1/b,-a); float f=-0.0f; printf("%g %g\n",f,-f); printf("%g %g\n",0.0-a, a*-1);
return 0;}
