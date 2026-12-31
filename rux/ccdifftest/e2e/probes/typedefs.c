#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
typedef struct{int x,y;}T;typedef int(*F)(T);typedef int A5[5];int ff(T t){return t.x*10+t.y;}
int main(void){
T a={1,2}; F f=ff; printf("%d %d %d\n",f(a),(int)sizeof(A5),((A5){1,2,3})[2]);
return 0;}
