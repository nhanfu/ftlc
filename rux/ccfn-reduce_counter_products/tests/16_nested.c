long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i >= n) break;
        long j = 0;
        for (;;) {
            if (j >= 4) break;
            s += a[i * 8 + j];
            j++;
        }
        i++;
    }
    return s;
}
int main(void) { return (int)f(100); }
