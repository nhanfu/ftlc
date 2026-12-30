long f(long *p, long *q, long n) {
    long s = 0;
    long i = 0;
    do {
        p[0] = p[0] + q[0];
        s = s + p[0];
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {1}; long q[1] = {2}; return f(p, q, 5); }
