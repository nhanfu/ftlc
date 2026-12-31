long g;
__attribute__((cold)) void slow(long *p) { *p = *p + 5; }
long f(long n, long m) {
    long i = 0;
    long s = 0;
    do {
        long j = 0;
        do {
            s = s + g;
            if (j == 2) slow(&s);
            j++;
        } while (j < m);
        i++;
    } while (i < n);
    return s;
}
long main(void) { g = 1; return f(4, 5) & 255; }
