union U { int w[2]; long l; };
extern void sink(long *);
void f(long *dst, int a, int b) {
    union U u;
    u.w[0] = a;
    u.w[1] = b;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
