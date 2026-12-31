long g;
__attribute__((cold)) void slow(long *p) { *p = *p + 5; }
long bump(long v) { return v * 3 + 1; }
long f(long n) {
    long i = 0;
    long s = 0;
    do {
        s = s + g;
        if (i == 3) {
            s = bump(s);
            slow(&s);
        }
        i++;
    } while (i < n);
    return s;
}
long main(void) { g = 2; return f(12) & 255; }
