#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
long f(char a,short b,int c,long d,unsigned char e,int g,char h,short i,int j,long k){return a+2*b+3*c+4*d+5*e+6*g+7*h+8*i+9*j+10*k;}double g(double a,float b,double c,float d,double e,float f,double g,float h,double i,float j,double k){return a+2*b+3*c+4*d+5*e+6*f+7*g+8*h+9*i+10*j+11*k;}double h(int a,double b,int c,float d,int e,double f,int g,float h,int i,double j,int k,double l,int m,double n,int o,double p){return a+b*c+d*e+f*g+h*i+j*k+l*m+n*o+p;}
int main(void){
printf("%ld\n",f(1,2,3,4,5,6,7,8,9,10)); printf("%g\n",g(1,2,3,4,5,6,7,8,9,10,11)); printf("%g\n",h(1,1.5,2,2.5f,3,3.5,4,4.5f,5,5.5,6,6.5,7,7.5,8,9.5));
return 0;}
