// aligned and _Alignas on static objects, before or after the specifiers
#include <stdio.h>
#include <stdint.h>
static int g_al __attribute__((aligned(64))) = 3;
__attribute__((aligned(128))) static char buf[10];
_Alignas(4096) char page[100];
struct __attribute__((aligned(64))) L{int x;};
static struct L ls[2];
int h __attribute__((aligned(32)));
int main(){static __attribute__((aligned(64))) double d=2.5;static char pad;static long q __attribute__((aligned(256)));
printf("%d %d %d %d %d %d %d %g %zu %d\n",(int)((uintptr_t)&g_al%64),(int)((uintptr_t)buf%128),(int)((uintptr_t)page%4096),(int)((uintptr_t)&ls[1]%64),(int)((uintptr_t)&h%32),(int)((uintptr_t)&d%64),(int)((uintptr_t)&q%256),d,sizeof ls,g_al+pad);return 0;}
