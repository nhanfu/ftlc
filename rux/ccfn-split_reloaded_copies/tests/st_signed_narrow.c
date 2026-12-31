union U { signed char b[8]; short h[4]; long l; };
extern void sink(long *);
void f(long *dst, signed char a, short s) {
    union U u;
    u.b[0] = a;
    u.b[1] = a;
    u.h[1] = s;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, -1, -2); return (int)d[0]; }
