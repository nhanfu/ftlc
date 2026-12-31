#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int n=11,s=0,k=(n+3)/4; switch(n%4){case 0:do{s+=1;case 3:s+=10;case 2:s+=100;case 1:s+=1000;}while(--k>0);} printf("%d\n",s);
return 0;}
