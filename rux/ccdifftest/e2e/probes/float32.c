#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
float a=16777216.0f; float b=a+1.0f; printf("%d %.9g\n",a==b,0.1f+0.2f); double d=0.1f; printf("%.17g %d\n",d,0.1f==0.1); float s=0; for(int i=0;i<100;i++)s+=0.1f; printf("%.9g\n",s); printf("%.9g %.17g\n",1.0f/3,1.0/3); int i=16777217; float f=i; printf("%.1f\n",f);
return 0;}
