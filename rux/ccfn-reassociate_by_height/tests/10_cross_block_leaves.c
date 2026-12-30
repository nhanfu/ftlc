long f(long a, long b, long c, long d, long e, long p) {
    long x = d * e;
    long r;
    if (p > 0) r = x + a + b + c;
    else r = a + b;
    return r;
}
int main(void) { return f(3, 4, 5, 6, 7, 1) & 0xff; }
