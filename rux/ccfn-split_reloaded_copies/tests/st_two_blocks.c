union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *d1, long *d2, unsigned char a, int c) {
    union U u;
    if (c) {
        u.b[0] = a;
        u.b[1] = a;
        u.b[2] = a;
        u.b[3] = a;
        *d1 = u.l;
    } else {
        u.b[4] = a;
        u.b[5] = a;
        u.b[6] = a;
        u.b[7] = a;
        *d2 = u.l;
    }
    sink(d1);
}
int main(void) { long d[4] = {0}; f(d, d + 1, 1, 1); return (int)d[0]; }
