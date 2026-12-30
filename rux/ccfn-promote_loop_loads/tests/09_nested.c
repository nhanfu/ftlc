long f(long *p, long n, long m) {
    long s = 0;
    long i = 0;
    do {
        long j = 0;
        do {
            p[0] = p[0] + j;
            s = s + p[0];
            j++;
        } while (j < m);
        p[1] = p[1] + i;
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[2] = {0, 0}; return f(p, 4, 5); }
