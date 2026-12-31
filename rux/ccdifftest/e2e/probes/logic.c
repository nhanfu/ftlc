#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int n=0; int r=(n++&&n++)||(n++>0); printf("%d %d\n",r,n); int*p=0; printf("%d %d\n",!p,p&&*p); printf("%d\n",(1,0)||2); r=!!5+!0; printf("%d\n",r); printf("%d\n",1<2<3); printf("%d\n",(3>2)+(2>=2)*2+(1!=1)*4);
return 0;}
