union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned char a, unsigned char c) {
    union U u;
    u.b[0] = a;
    u.b[1] = c;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
