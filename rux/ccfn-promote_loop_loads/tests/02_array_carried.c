void f(long *a, long n) {
    long i = 1;
    do {
        a[i] = a[i - 1] + 1;
        i++;
    } while (i < n);
}
long main(void) { long a[16] = {0}; f(a, 16); return a[15]; }
