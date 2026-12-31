#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a=3; int b=({int q=a*2; q+1;}); printf("%d\n",b);
return 0;}
