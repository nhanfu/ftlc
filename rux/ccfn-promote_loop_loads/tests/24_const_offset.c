long f(long *p, long n) {
    long i = 0;
    do {
        p[3] = p[3] + i;
        p[-1] = p[3] - 1;
        i++;
    } while (i < n);
    return p[3];
}
long main(void) { long p[8] = {0}; return f(p + 2, 6) & 255; }
