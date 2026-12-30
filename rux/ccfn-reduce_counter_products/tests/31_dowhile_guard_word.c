long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    if (n <= 0) return 0;
    do {
        s += a[i * 8] + a[i * 6];
        i++;
    } while (i < n);
    return s + i;
}
int main(void) { return (int)f(100); }
