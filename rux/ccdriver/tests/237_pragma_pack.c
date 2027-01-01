// #pragma pack(n), pack(), push and pop cap member alignment, explicit aligned attributes included
#include <stdio.h>
#include <stddef.h>
#pragma pack(1)
struct A { char a; int b; short c; };
#pragma pack()
struct B { char a; int b; };
#pragma pack(push, 4)
struct C { char a; double d; long long l; char e __attribute__((aligned(8))); };
typedef struct { char x; double y; } D;
union U { char a[5]; int b; };
#pragma pack(push, lbl, 2)
struct G { char a; long b; };
#pragma pack(pop)
struct H { char a; long b; };
#pragma pack(pop)
struct E { char a; double d; };
struct F { struct A a; char c; struct E e; };
_Pragma("pack(1)")
struct I { char a; struct J { char b; int c; } j; };
_Pragma("pack()")

static struct A bump(struct A v) { v.a++; v.b += 2; v.c += 3; return v; }

int main(void) {
    printf("%zu %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(struct A), sizeof(struct B), sizeof(struct C),
           offsetof(struct C, l), offsetof(struct C, e), sizeof(D), sizeof(union U), sizeof(struct E), sizeof(struct F));
    printf("%zu %zu %zu %zu %zu\n", sizeof(struct G), sizeof(struct H), sizeof(struct I), offsetof(struct I, j.c),
           _Alignof(struct C));
    static struct C s = {5, 6.5, 7, 8};
    struct C c = {1, 2.5, 3, 4};
    printf("%d %g %lld %d %d %g %lld %d\n", c.a, c.d, c.l, c.e, s.a, s.d, s.l, s.e);
    struct A x = {1, 1000, 7}, y = bump(x), arr[3] = {x, y, bump(y)};
    printf("%d %d %d %d %d %zu\n", y.a, y.b, y.c, arr[2].b, arr[2].c, sizeof arr);
    return 0;
}
