long f(long a, long b, long c, long d, long p) {
    long r = a;
    if (p > 0) r = (d * a) * b * (c * 7) * 3;
    return r;
}
int main(void) { return f(3, 4, 5, 6, 1) & 0xff; }
