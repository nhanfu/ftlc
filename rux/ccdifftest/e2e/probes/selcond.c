#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int mx(int a,int b){return a>b?a:b;}int ab(int a){return a<0?-a:a;}int cl(int x){if(x<-128)x=-128;else if(x>127)x=127;return x;}
int main(void){
for(int i=-2;i<3;i++)printf("%d %d %d,",mx(i,0),ab(i),cl(i*100));puts("");
return 0;}
