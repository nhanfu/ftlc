union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned short s) {
    union U u;
    u.l = 0;
    *(unsigned short *)(u.b + 1) = s;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 2); return (int)d[0]; }
