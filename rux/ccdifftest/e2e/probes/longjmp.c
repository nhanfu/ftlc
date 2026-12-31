#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <setjmp.h>
static jmp_buf j;

int main(void){
int r=setjmp(j); if(r<3){printf("%d ",r);longjmp(j,r+1);} puts("");
return 0;}
