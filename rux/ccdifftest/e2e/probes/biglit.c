#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%lu %ld\n",18446744073709551615UL,-9223372036854775807L-1); double d=1e308; printf("%g %g %g\n",d,5e-324,1.7976931348623157e308); printf("%.20g\n",0.1); printf("%.17g\n",123456789012345678.0); printf("%g\n",1.f); printf("%g\n",.5);
return 0;}
