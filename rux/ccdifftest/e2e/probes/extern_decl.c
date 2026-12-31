#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int gg=5;int gg2[3]={1,2,3};
int main(void){
extern int gg; printf("%d\n",gg);{extern int gg2[];printf("%d\n",gg2[1]);}
return 0;}
