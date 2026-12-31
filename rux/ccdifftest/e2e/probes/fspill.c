#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
double x=1.25;void foo(void){x+=1;}
int main(void){
double a=x,b=a*3,c=b+a,d=c/7,e=d*b,f=e-c,g=f+a,h=g*e,i=h-d,j=i*c;for(int z=0;z<3;z++){a+=j;b-=a;c+=b;d-=c;e+=d;f-=e;g+=f;h-=g;i+=h;j-=i;foo();}printf("%.17g\n",a+b+c+d+e+f+g+h+i+j);
return 0;}
