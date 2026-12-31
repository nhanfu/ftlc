union U { unsigned char b[8]; unsigned int w; long l; };
extern void sink(long *);
void f(long *dst, unsigned int a, unsigned char c, unsigned char d, unsigned char e, unsigned char g) {
    union U u;
    u.w = a;
    u.b[4] = c;
    u.b[5] = d;
    u.b[6] = e;
    u.b[7] = g;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2, 3, 4, 5); return (int)d[0]; }
