long g(long v) { return v + 1; }
long f(long *p, long n) {
    long i = 0;
    do {
        p[0] = g(p[0]);
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[1] = {0}; return f(p, 4) & 255; }
