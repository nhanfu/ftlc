long f(long *p, long n) {
    long i = 0;
    do {
        if (p[1] == i) break;
        p[0] = p[0] + i;
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[2] = {0, 6}; return f(p, 10) & 255; }
