long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i >= n) break;
        s += a[i * 8];
        i++;
    }
    long t = i * 3;
    return s + t;
}
int main(void) { return (int)f(100); }
