#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int c(const void*a,const void*b){return *(int*)a-*(int*)b;}
int main(void){
int a[6]={5,2,9,1,7,3}; qsort(a,6,sizeof(int),c); for(int i=0;i<6;i++)printf("%d ",a[i]); puts("");
return 0;}
