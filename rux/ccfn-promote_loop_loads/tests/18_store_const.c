long f(long *p, long n) {
    long s = 0;
    long i = 0;
    do {
        s = s + p[0];
        p[0] = 7;
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {1}; return f(p, 5) & 255; }
