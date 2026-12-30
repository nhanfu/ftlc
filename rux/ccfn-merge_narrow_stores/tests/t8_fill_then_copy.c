union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(long *dst, unsigned char a) {
    union U u;
    u.l = 5;
    u.b[7] = a;
    *dst = u.l;
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1); return (int)d[0]; }
