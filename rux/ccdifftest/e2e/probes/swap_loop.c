#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned a=48,b=36; while(b){unsigned t=a%b;a=b;b=t;} printf("%u\n",a); int x=1,y=2,z=3; for(int i=0;i<4;i++){int t=x;x=y;y=z;z=t;} printf("%d%d%d\n",x,y,z);
return 0;}
