union U { unsigned char b[16]; long l[2]; };
extern void sink(long *);
void f(long *dst, unsigned char a, unsigned char c) {
    union U u;
    u.b[8] = a;
    u.b[9] = c;
    *dst = u.l[1];
    sink(dst);
}
int main(void) { long d[4] = {0}; f(d, 1, 2); return (int)d[0]; }
