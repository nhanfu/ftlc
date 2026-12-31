#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static const char*const m[]={"a","bb","ccc",0};
int main(void){
for(int i=0;m[i];i++)printf("%s%c",m[i],"\n,"[i<2]); printf("%d\n",(int)(sizeof m/sizeof*m)); char g[2][4]={"abc","de"}; printf("%s %s\n",g[0],g[1]);
return 0;}
