#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int s=0;for(int i=0;i<12;i++){switch(i%4){case 0:continue;case 1:switch(i%3){case 0:s+=1;break;default:s+=10;}break;case 2:s+=100;default:s+=1000;}s*=2;s%=100003;}printf("%d\n",s);
return 0;}
