#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[10]={5,3,8,1,9,2,7,6,4,0};for(int i=0;i<10;i++)for(int j=0;j+1<10-i;j++)if(a[j]>a[j+1]){int t=a[j];a[j]=a[j+1];a[j+1]=t;}for(int i=0;i<10;i++)printf("%d",a[i]);puts("");
return 0;}
