#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
double v[6]={0.9,-0.9,1e5,-65537.5,255.99,-129.1};
int main(void){
for(int i=0;i<6;i++){double d=v[i];printf("%d %ld %u %d %d %d|",(int)d,(long)d,(unsigned)(long)d,(short)(int)d,(unsigned char)(int)d,(signed char)(int)d);}puts("");float f=v[1];int i=f;f=i;f/=3;printf("%.9g %d\n",f,(int)(f*10));unsigned u=4000000000u;double d=u;f=u;printf("%g %g %g\n",d,f,(double)(int)u);
return 0;}
