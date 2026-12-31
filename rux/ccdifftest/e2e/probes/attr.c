#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
__attribute__((noinline)) static int f(int x __attribute__((unused))){return 4;}
int main(void){
printf("%d\n",f(1));
return 0;}
