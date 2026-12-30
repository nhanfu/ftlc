long f(long *p, long n) {
    long i = 0;
    do {
        p[0] = p[0] + i;
        i++;
    } while (i < n);
    long j = 0;
    do {
        p[0] = p[0] * 2 + p[1];
        p[1] = p[1] + j;
        j++;
    } while (j < n);
    return p[0];
}
long main(void) { long p[2] = {0, 1}; return f(p, 5) & 255; }
