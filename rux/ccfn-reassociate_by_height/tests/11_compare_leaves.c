long f(long a, long b, long c, long d, long e) {
    return (a < b) + (c < d) + d * e + a + b;
}
int main(void) { return f(3, 4, 5, 6, 7) & 0xff; }
