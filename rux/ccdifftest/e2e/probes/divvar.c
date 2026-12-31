#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int v[5]={-7,-1,0,7,2147483647};
int main(void){
for(int i=-3;i<4;i++)if(i)printf("%d %d %ld ",100/i,-100%i,1000000007L*9/i);puts("");for(unsigned i=1;i<20;i+=3)printf("%u %u ",4000000000u/i,4000000000u%i);puts("");for(int k=0;k<5;k++)printf("%d %d %d %d %d,",v[k]/2,v[k]%2,v[k]/7,v[k]%16,v[k]/-8);puts("");
return 0;}
