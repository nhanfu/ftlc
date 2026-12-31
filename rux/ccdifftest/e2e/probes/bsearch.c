#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int c(const void*a,const void*b){return*(const int*)a-*(const int*)b;}
int main(void){
int a[5]={1,3,5,7,9},k=7;int*p=bsearch(&k,a,5,4,c);printf("%d\n",(int)(p-a));
return 0;}
