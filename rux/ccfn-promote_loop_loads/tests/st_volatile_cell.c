long f(volatile long *p, long n) {
    long i = 0;
    long s = 0;
    do {
        s = s + p[0];
        p[0] = s;
        i++;
    } while (i < n);
    return s;
}
long main(void) { volatile long p[1] = {1}; return f(p, 5) & 255; }
