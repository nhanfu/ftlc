#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
double v[5]={1,-2,3.5,2,-8};
int main(void){
double m=v[0],s=0;for(int i=1;i<5;i++){if(v[i]>m)m=v[i];s+=v[i]*v[i];}printf("%g %g\n",m,s);float a=0;for(int i=0;i<5;i++)a+=(float)v[i];printf("%g\n",a);
return 0;}
