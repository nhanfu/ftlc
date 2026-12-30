long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i >= n) break;
        s += a[i * 8 + 1];
        a[i * 8] = s;
        i = i + 1;
    }
    return s;
}
int main(void) { return (int)f(100); }
