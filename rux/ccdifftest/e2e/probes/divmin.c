#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int m=-2147483647-1; long lm=-9223372036854775807L-1; printf("%d %d %ld %ld\n",m/2,m%7,lm/3,lm%10); volatile int d=-1; printf("%d\n",(m+1)/d); printf("%ld\n",(lm+1)/-1L); printf("%d %d\n",m/m,5/m);
return 0;}
