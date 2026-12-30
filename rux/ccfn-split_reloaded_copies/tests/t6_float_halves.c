union U { float f[2]; long l; };
extern void sink(long *);
void f(long *dst, float a, float b) {
    union U u;
    u.f[0] = a;
    u.f[1] = b;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1.0f, 2.0f); return (int)d[0]; }
