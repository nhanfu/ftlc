void f(long *a, long n, long x) {
    long i = 0;
    do {
        a[i + 1] = a[i] + x;
        i++;
    } while (i < n);
}
long main(void) { long a[20] = {1}; f(a, 16, 3); return a[15] & 255; }
