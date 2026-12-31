#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[8]; memset(a,-1,sizeof a); memcpy(a+2,(int[]){7,8},8); memmove(a+3,a+2,12); for(int i=0;i<8;i++)printf("%d ",a[i]); printf("%d %d\n",memcmp(a,a+1,4)==0,memcmp("abc","abd",3)<0); char s[20]; strcpy(s,"abc"); strcat(s,"def"); printf("%s %d %d\n",s,(int)strlen(s),strcmp(s,"abd")<0); strncpy(s,"zz",5); printf("%d\n",s[4]);
return 0;}
