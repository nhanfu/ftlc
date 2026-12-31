#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int x){if(x<0)return -1;for(int i=0;i<10;i++){if(x==i)return i+100;while(x>400){x-=100;if(x<450)return x;}}return 0;}
int main(void){
printf("%d %d %d\n",f(-5),f(0),f(500));
return 0;}
