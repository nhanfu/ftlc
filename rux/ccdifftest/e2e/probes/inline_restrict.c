#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static inline int sq(int x){return x*x;}static void cp(int*restrict d,const int*restrict s,int n){while(n--)*d++=*s++;}
int main(void){
int a[3]={1,2,3},b[3]; cp(b,a,3); printf("%d %d\n",b[2],sq(5)); 
return 0;}
