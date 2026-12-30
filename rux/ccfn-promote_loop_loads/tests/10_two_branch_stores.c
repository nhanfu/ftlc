long f(long *p, long n) {
    long i = 0;
    do {
        if (i & 1)
            p[0] = i;
        else
            p[0] = p[0] + 2;
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[1] = {0}; return f(p, 9); }
