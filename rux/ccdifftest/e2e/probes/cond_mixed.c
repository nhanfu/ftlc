#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int c=0; unsigned u=1; long r = c? -1 : u; printf("%ld\n",r); r = 1? -1 : u; printf("%ld\n",r); double d = 1? 3 : 2.5; printf("%f\n",d);
return 0;}
