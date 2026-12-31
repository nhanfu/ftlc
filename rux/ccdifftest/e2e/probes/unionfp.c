#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
union U{double d;unsigned long l;float f;unsigned i;};
int main(void){
union U u; u.d=1.0; printf("%lx\n",u.l); u.f=1.0f; printf("%x\n",u.i); u.l=0x4000000000000000; printf("%g\n",u.d); union U v=u; printf("%g\n",v.d);
return 0;}
