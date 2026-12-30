long f(long *p, long n) {
    long i = 0;
    do {
        p[0] = p[0] + i;
        p[0] = p[0] * 3 + 1;
        p[0] = p[0] ^ i;
        p[0] = p[0] + i * 7;
        p[0] = p[0] - 5;
        p[0] = p[0] + i;
        p[0] = p[0] * 3 + 2;
        p[0] = p[0] ^ (i << 2);
        p[0] = p[0] + i * 11;
        p[0] = p[0] - 9;
        p[0] = p[0] + i;
        p[0] = p[0] * 5 + 1;
        p[0] = p[0] ^ i;
        p[0] = p[0] + i * 13;
        p[0] = p[0] - 4;
        p[0] = p[0] + i;
        i++;
    } while (i < n);
    return p[0];
}
long main(void) { long p[1] = {1}; return f(p, 7) & 255; }
