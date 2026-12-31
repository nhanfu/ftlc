#include <stdio.h>
struct S{char a; long b;};
int main(void){printf("%d\n",(int)__builtin_offsetof(struct S,b)); return 0;}
