double f(double *d, long n) {
    long i = 0;
    do {
        d[0] = d[0] + 1.5;
        i++;
    } while (i < n);
    return d[0];
}
long main(void) { double d[1] = {0.25}; return (long)f(d, 4); }
