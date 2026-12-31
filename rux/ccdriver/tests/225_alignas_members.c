#include <stdio.h>
#include <stddef.h>
#include <stdalign.h>
struct A { char c; _Alignas(16) int x; };
struct B { char c; alignas(32) char d; _Alignas(double) char e; };
int main(){ struct A a; printf("%d %d %zu %d %d %zu\n",(int)sizeof(struct A),(int)_Alignof(struct A),offsetof(struct A,x),(int)sizeof(struct B),(int)_Alignof(struct B),offsetof(struct B,e)); return 0; }
