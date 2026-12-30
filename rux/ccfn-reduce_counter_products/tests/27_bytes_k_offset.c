unsigned char a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    if (n <= 0) return 0;
    for (;;) {
        s += a[(i + 1) * 6];
        i++;
        if (i < n) continue;
        break;
    }
    return s;
}
int main(void) { return (int)f(100); }
