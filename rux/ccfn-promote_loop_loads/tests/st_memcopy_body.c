struct pair { long a; long b; };
long f(long *p, long n) {
    long i = 0;
    long s = 0;
    struct pair x = {1, 2};
    struct pair y;
    do {
        s = s + p[0];
        y = x;
        x.a = x.a + y.b;
        i++;
    } while (i < n);
    return s + x.a;
}
long main(void) { long p[1] = {4}; return f(p, 5) & 255; }
