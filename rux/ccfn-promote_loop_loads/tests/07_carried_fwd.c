void f(long *a, long n, long x) {
    long i = 1;
    do {
        a[i] = a[i - 1] + x;
        i++;
    } while (i < n);
}
long main(void) { long a[16] = {1}; f(a, 16, 3); return a[15]; }
