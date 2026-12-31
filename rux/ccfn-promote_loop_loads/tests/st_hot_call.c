long g;
long bump(long v) { return v * 3 + 1; }
long f(long n) {
    long i = 0;
    long s = 0;
    do {
        s = s + g;
        s = bump(s);
        i++;
    } while (i < n);
    return s;
}
long main(void) { g = 1; return f(4) & 255; }
