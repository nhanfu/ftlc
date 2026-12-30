union U { short h[4]; long l; };
extern void sink(long *);
void f(long *dst, short a, short b) {
    union U u;
    u.h[1] = a;
    u.h[3] = b;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
