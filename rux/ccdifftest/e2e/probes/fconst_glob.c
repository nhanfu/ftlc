#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
double d=2.0*3.5+1.0; float f=1.5f/0.5f; struct{double x;}s={-1.0/3};
int main(void){
printf("%g %g %g\n",d,(double)f,s.x);
return 0;}
