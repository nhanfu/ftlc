void f(long *p, long n) {
    long i = 0;
    do {
        *p = *p + i;
        i++;
    } while (i < n);
}
long main(void) { long x = 0; f(&x, 10); return x; }
