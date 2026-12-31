#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <setjmp.h>
static jmp_buf j;

int main(void){
volatile int n=0;if(setjmp(j)<3){n++;longjmp(j,n);}printf("%d\n",n);
return 0;}
