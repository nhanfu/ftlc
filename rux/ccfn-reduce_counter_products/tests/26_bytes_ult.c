unsigned char a[4096];
long f(unsigned long n) {
    long s = 0;
    unsigned long i = 0;
    for (;;) {
        s += a[i * 6];
        i++;
        if (i < n) continue;
        break;
    }
    return s + (long)i;
}
int main(void) { return (int)f(100); }
