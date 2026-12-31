#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int i=0,s=0;do{i++;if(i%3==0)continue;s+=i;}while(i<10);printf("%d\n",s);
return 0;}
