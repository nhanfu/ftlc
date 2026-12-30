unsigned char a[4096];
long f(unsigned long n) {
    long s = 0;
    unsigned long i = 0;
    do {
        s += a[i * 6];
        i++;
    } while (i < n);
    return s + (long)i;
}
int main(void) { return (int)f(100); }
