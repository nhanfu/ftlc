union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *d1, long *d2, unsigned char a, unsigned char c) {
    union U u;
    u.b[0] = a;
    u.b[1] = c;
    *d1 = u.l;
    u.b[2] = c;
    *d2 = u.l;
    sink(d1);
}
int main(void) { long d[4] = {0}; f(d, d + 1, 1, 2); return (int)d[0]; }
