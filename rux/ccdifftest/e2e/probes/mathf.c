#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

int main(void){
printf("%.10g %.10g %.10g %.10g %.10g %g %g\n",sqrt(2),sin(1),pow(2,.5),fabs(-3.5),floor(-2.5),fmod(7,3),ceil(2.1)); printf("%g %g\n",sqrtf(2),fabsf(-1.5f)); printf("%d %d\n",isnan(0.0/0.0)!=0,isinf(1e308*10)!=0); printf("%g %g\n",fmax(1,2),copysign(3,-1)); printf("%ld %g\n",lround(2.5),round(-2.5));
return 0;}
