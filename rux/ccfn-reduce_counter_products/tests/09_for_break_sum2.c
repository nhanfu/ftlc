long a[4096];
long f(void) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i >= 1000) break;
        s += a[i * 8];
        s += a[i * 24];
        i += 1;
    }
    return s;
}
int main(void) { return (int)f(); }
