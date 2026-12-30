struct S { unsigned char a, b, c, d; int e; };
extern void sink(long *);
void f(long *dst, unsigned char x, unsigned char y) {
    union { struct S s; long l; } u;
    u.s.a = x;
    u.s.b = y;
    u.s.e = 7;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
