long f(long *p, long n) {
    long i = 0;
    long s = 0;
    do {
        if (i == 3)
            p[0] = p[0] + i;
        s = s + p[0];
        i++;
    } while (i < n);
    return s;
}
long main(void) { long p[1] = {1}; return f(p, 8) & 255; }
