long f(long n, long a, long b) {
    long s = 0;
    long i;
    for (i = 0; i < n; i++) {
        s = s + i * a + b + a;
    }
    return s;
}
int main(void) { return f(10, 3, 4) & 0xffff; }
