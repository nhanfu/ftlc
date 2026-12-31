#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
struct S{char a;int b;short c;long d[3];};
int main(void){
printf("%d %d\n",(int)offsetof(struct S,c),(int)offsetof(struct S,d[2]));
return 0;}
