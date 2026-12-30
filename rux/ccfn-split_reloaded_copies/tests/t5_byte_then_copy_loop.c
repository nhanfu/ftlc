union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned char a, unsigned char c, unsigned char d) {
    union U u;
    u.b[0] = a;
    u.b[1] = c;
    u.b[2] = d;
    dst[0] = u.l;
    dst[1] = u.l + 1;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2, 3); return (int)d[0]; }
