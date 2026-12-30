long a[4096];
long f(unsigned long n) {
    long s = 0;
    unsigned long i = 0;
    for (;;) {
        if (i >= n) break;
        s += a[i * 6];
        i++;
    }
    return (long)s;
}
int main(void) { return (int)f(100); }
