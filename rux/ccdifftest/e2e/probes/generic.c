#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d\n",_Generic(1L,int:1,long:2,default:3));
return 0;}
