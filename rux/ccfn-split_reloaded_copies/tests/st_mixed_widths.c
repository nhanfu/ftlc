union U { unsigned char b[8]; short h[4]; int w[2]; long l; };
extern void sink(long *);
void f(long *dst, short s, unsigned char c, unsigned char e, int i) {
    union U u;
    u.h[0] = s;
    u.b[2] = c;
    u.b[3] = e;
    u.w[1] = i;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2, 3, 4); return (int)d[0]; }
