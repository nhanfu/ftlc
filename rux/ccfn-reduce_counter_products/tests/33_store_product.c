unsigned char a[4096];
long f(long n) {
    long i = 0;
    if (n <= 0) return 0;
    do {
        a[i * 6] = (unsigned char)i;
        i++;
    } while (i < n);
    return i;
}
int main(void) { return (int)f(100); }
