#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
double d=1.5; d++; ++d; d--; float f=0.1f; f++; f+=0.1; f*=3; printf("%.17g %.9g\n",d,f); int i=7; i*=1.5; i+=0.7; printf("%d\n",i); unsigned char c=10; c*=2.6; printf("%d\n",c); i/=2.0; printf("%d\n",i);
return 0;}
