long f(long a, long b, long c, long d) {
    long x = a * 2;
    return x * b * (c * 5) * d;
}
int main(void) { return f(3, 4, 5, 6) & 0xff; }
