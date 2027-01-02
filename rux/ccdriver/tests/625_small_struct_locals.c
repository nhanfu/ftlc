// small locals split into fields before inlining: the shapes that could go wrong
#include <stdio.h>
#include <string.h>

struct pair { int a, b; };
struct mixed { char c; short s; int i; long l; float f; double d; };
union both { long l; int i[2]; char c[8]; };
struct nest { struct pair p[2]; char tag[5]; };
struct bits { unsigned a : 3, b : 9; int c : 7; };
struct big { long v[8]; };

static int pairs(int x, int y) {
    struct pair p = { x, y }, q = p;
    q.a += p.b;
    p = q;
    return p.a * 31 + p.b;
}
static long mixes(int x) {
    struct mixed m = { 0 };
    m.c = x; m.s = x * 300; m.i = x * 70000; m.l = (long)x * 5000000000L; m.f = x / 3.0f; m.d = x / 7.0;
    struct mixed n = m;
    return n.c + n.s + n.i + n.l + (long)(n.f * 100) + (long)(n.d * 100);
}
static long overlaps(long x) {
    union both u, v;
    u.l = x;
    u.i[1] ^= u.i[0];
    u.c[3] = 7;
    v = u;
    return v.l + v.i[0] + v.c[7];
}
static int nested(int x) {
    struct nest n = { { { x, x + 1 }, { x + 2, x + 3 } }, "abcd" };
    struct nest o = n;
    o.p[1] = o.p[0];
    o.tag[x & 3] = 'z';
    return o.p[0].a + o.p[1].b + (int)strlen(o.tag) + o.tag[1];
}
static int fields(int x) {
    struct bits b = { 0, 0, 0 };
    b.a = x; b.b = x * 3; b.c = -x;
    return b.a + b.b * 10 + b.c * 1000;
}
static void bump(struct pair *p) { p->a++; p->b += 2; }
static int escapes(int x) {
    struct pair p = { x, x };
    bump(&p);
    int *q = &p.b;
    *q += 5;
    return p.a * 100 + p.b;
}
static struct pair make(int x) { struct pair p = { x, -x }; return p; }
static int returns(int x) { struct pair a = make(x), b = make(x + 1); return a.a * b.b + a.b * b.a; }
static long zeroed(int x) {
    struct big b;
    memset(&b, 0, sizeof b);
    b.v[x & 7] = x;
    struct big c = b;
    long s = 0;
    for (int i = 0; i < 8; i++) s = s * 7 + c.v[i];
    return s;
}
static int arrays(int x) {
    int a[6] = { 1, 2, 3 };
    a[5] = x;
    int s = 0;
    for (int i = 0; i < 6; i++) s = s * 3 + a[i];
    return s;
}

int main(int argc, char **argv) {
    for (int x = argc - 3; x < 20; x += 3)
        printf("%d %ld %ld %d %d %d %d %ld %d\n", pairs(x, x * x), mixes(x), overlaps(x * 123456789L), nested(x + 2), fields(x),
               escapes(x), returns(x), zeroed(x), arrays(x));
    return 0;
}
