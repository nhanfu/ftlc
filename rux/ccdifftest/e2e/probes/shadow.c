#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int x_g;int x_(void){return 7;}
int main(void){
int x=1;{int x=2;{int x=x_();x_g=x;}printf("%d ",x);}printf("%d %d\n",x,x_g); for(int x=5;x<6;x++)printf("%d\n",x);
return 0;}
