long f(long *p, int *q, long n) {
    long i = 0;
    do {
        p[0] = p[0] + 1;
        q[0] = q[0] + 1;
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[1] = {0}; int q[1] = {0}; return f(p, q, 6); }
