union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned char a, unsigned short s) {
    union U u;
    u.l = 0;
    u.b[0] = a;
    *(unsigned short *)(u.b + 2) = s;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
