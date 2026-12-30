long f(long a, long b, long c, long d, long e, long x, long y) {
    long p = d * e + a + b + c;
    long q = x * y | a | b | c;
    return p * q;
}
int main(void) { return f(3, 4, 5, 6, 7, 8, 9) & 0xff; }
