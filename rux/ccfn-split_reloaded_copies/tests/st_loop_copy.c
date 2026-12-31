union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned char a, int n) {
    union U u;
    for (int i = 0; i < n; i++) {
        u.b[0] = a + i;
        u.b[1] = a;
        dst[i] = u.l;
    }
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 3); return (int)d[0]; }
