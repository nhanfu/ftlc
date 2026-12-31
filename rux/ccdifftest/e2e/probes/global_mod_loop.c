#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int g;void inc(void){g++;}
int main(void){
for(int i=0;i<5;i++){inc();if(g>3)break;} printf("%d\n",g); int*p=&g; *p=10; printf("%d\n",g); inc(); printf("%d\n",*p);
return 0;}
