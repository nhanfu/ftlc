#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[10]; int*x=a+7,*y=a+2; printf("%ld %d %d\n",(long)(x-y),x>y,(int)((char*)x-(char*)y));
return 0;}
