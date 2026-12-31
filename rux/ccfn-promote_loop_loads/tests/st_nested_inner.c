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
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {1}; return f(p, 3, 4) & 255; }
