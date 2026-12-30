long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        s += a[i * 6];
        i++;
        if (i < n) continue;
        break;
    }
    return s + i;
}
int main(void) { return (int)f(100); }
