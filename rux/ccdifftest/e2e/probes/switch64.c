#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(long x){switch(x){case 4294967296L:return 1;case 0:return 2;case -1:return 3;case 9223372036854775807L:return 4;case 4294967295L:return 5;}return 9;}
int main(void){
printf("%d %d %d %d %d\n",f(4294967296L),f(0),f(-1),f(9223372036854775807L),f(4294967295L));
return 0;}
