long f(long *p, long n) {
    long i = 0;
    while (1) {
        p[0] = p[0] + i;
        i++;
        if (i >= n)
            break;
    }
    return p[0];
}
long main(void) { long p[1] = {0}; return f(p, 7) & 255; }
