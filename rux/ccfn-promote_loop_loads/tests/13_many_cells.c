long f(long *a, long *b, long *c, long n) {
    long i = 0;
    do {
        a[0] = a[0] + 1;
        b[0] = b[0] + a[0];
        c[0] = c[0] + b[0];
        a[1] = a[1] + c[0];
        b[1] = b[1] + a[1];
        c[1] = c[1] + b[1];
        i++;
    } while (i < n);
    return a[0] + b[0] + c[0];
}
long main(void) { long a[2] = {0, 0}; long b[2] = {0, 0}; long c[2] = {0, 0}; return f(a, b, c, 5) & 255; }
