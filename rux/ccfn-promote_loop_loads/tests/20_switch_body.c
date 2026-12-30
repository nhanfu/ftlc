long f(long *p, long n) {
    long i = 0;
    do {
        switch (i & 3) {
        case 0: p[0] = p[0] + 1; break;
        case 1: p[0] = p[0] + 2; break;
        default: p[0] = p[0] + 3; break;
        }
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[1] = {0}; return f(p, 9) & 255; }
