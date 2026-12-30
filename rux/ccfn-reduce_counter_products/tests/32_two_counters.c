long a[4096];
long b[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    long j = 0;
    for (;;) {
        if (i >= n) break;
        s += a[i * 8] + b[j * 16];
        i++;
        j += 2;
    }
    return s;
}
int main(void) { return (int)f(100); }
