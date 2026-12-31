#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int s=0;for(int i=0;i<10;i++)for(int j=i;j<10;j++){if(j==5)continue;if(i*j>40)break;for(int k=0;k<3;k++)s+=i*j-k;}printf("%d\n",s);
return 0;}
