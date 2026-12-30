long f(long *a, long n) {
    long i = 0;
    do {
        a[i + 2] = a[i + 1] * 2 + a[i];
        i++;
    } while (i < n);
    return a[n + 1];
}
long main(void) { long a[24] = {1, 2}; return f(a, 16) & 255; }
