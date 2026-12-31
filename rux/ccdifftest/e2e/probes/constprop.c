#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
const int n=5;static const int t[4]={1,2,3,4};int s=0;for(int i=0;i<n-1;i++)s+=t[i]*n;printf("%d\n",s);enum{K=3};int a[K+n-5+2];printf("%d\n",(int)sizeof a);
return 0;}
