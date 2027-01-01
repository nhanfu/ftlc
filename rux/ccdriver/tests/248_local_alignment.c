#include <stdio.h>
#include <stdint.h>
#include <stdalign.h>
struct __attribute__((aligned(64))) L { int v; };
int main(void){ alignas(16) char buf[32]; buf[0]=1; __attribute__((aligned(8))) int x = 3; _Alignas(64) float f[8] = {1,2,3}; struct L l = {4}; struct L arr[3] = {{1}};
 printf("%d %d %d %d %d %g %d %d %zu\n", buf[0], x, (int)((uintptr_t)buf%16), (int)((uintptr_t)f%64), 0, f[2], l.v, arr[0].v, sizeof arr); return 0; }
