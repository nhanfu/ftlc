#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct __attribute__((packed)) P{char a;int b;};struct Q{char a;long b;short c;};
int main(void){
printf("%d %d %d\n",(int)sizeof(struct P),(int)sizeof(struct Q),(int)_Alignof(double));
return 0;}
