#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a=1,b; b=(a++,a+5); printf("%d %d\n",a,b); for(int i=0,j=10;i<j;i++,j--)a+=i*j; printf("%d\n",a);
return 0;}
