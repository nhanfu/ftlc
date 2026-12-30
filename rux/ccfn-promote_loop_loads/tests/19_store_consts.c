long f(long *p, long n) {
    long s = 0;
    long i = 0;
    do {
        s = s + p[0];
        if (i & 1)
            p[0] = -3;
        else
            p[0] = 123456789012;
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {1}; return f(p, 6) & 255; }
