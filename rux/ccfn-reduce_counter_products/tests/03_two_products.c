long a[4096];
long b[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i == n) break;
        s += a[i * 16] + b[i * 16 + 2];
        i += 2;
    }
    return s;
}
int main(void) { return (int)f(100); }
