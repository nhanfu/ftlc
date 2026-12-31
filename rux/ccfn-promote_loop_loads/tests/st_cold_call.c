long g;
__attribute__((cold)) void slow(long *p) { *p = *p + 5; }
long f(long n) {
    long i = 0;
    long s = 0;
    do {
        s = s + g;
        if (i == 7) slow(&s);
        i++;
    } while (i < n);
    return s;
}
long main(void) { g = 1; return f(20) & 255; }
