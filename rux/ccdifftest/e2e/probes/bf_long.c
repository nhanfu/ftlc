#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned long a:33;long b:31;};
int main(void){
struct B b={0}; b.a=0x1ffffffffUL; b.b=-5; printf("%lx %ld %d\n",(unsigned long)b.a,(long)b.b,(int)sizeof b); b.a+=1; b.b*=3; printf("%lx %ld\n",(unsigned long)b.a,(long)b.b);
return 0;}
