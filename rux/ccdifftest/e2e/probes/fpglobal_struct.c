#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static int A(int x){return x+1;}static int B(int x){return x*9;}struct{const char*n;int(*f)(int);}t[]={{"a",A},{"b",B}};
int main(void){
printf("%d %s\n",t[1].f(3),t[0].n);
return 0;}
