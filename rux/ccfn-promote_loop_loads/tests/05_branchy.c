long f(long *p, long n) {
    long s = 0;
    long i = 0;
    do {
        if (i & 1)
            p[0] = p[0] + i;
        s = s + p[0];
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {0}; return f(p, 9); }
