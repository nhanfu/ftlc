long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    while (i < n) {
        s += a[(i << 5) + 3];
        i = i + 1;
    }
    return s;
}
int main(void) { return (int)f(100); }
