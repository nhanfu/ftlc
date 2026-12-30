void f(long *p, long n) {
    long i = 0;
    do {
        p[0] = i;
        p[1] = p[0] * 2;
        i = i + 1;
    } while (i < n);
}
long main(void) { long p[2] = {0, 0}; f(p, 7); return p[1]; }
