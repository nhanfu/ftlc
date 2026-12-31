long f(long *p, long *q, long n) {
    long i = 0;
    long s = 0;
    do {
        s = s + p[0];
        q[0] = q[0] + 1;
        i++;
    } while (i < n);
    return s;
}
long main(void) { long a[1] = {2}; return f(a, a, 5) & 255; }
