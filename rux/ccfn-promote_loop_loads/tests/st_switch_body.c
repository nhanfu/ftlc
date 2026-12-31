long f(long *p, long n) {
    long i = 0;
    do {
        switch (i & 3) {
        case 0: p[0] = p[0] + 1; break;
        case 1: p[0] = p[0] * 2; break;
        case 2: break;
        default: p[1] = p[1] + p[0]; break;
        }
        i++;
    } while (i < n);
    return p[0] + p[1];
}
long main(void) { long p[2] = {1, 2}; return f(p, 9) & 255; }
