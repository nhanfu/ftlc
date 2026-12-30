long f(long a, long b, long c, long d, long e) {
    long k = e * 9;
    return k * a * b * 7 * c * d;
}
int main(void) { return f(3, 4, 5, 6, 7) & 0xff; }
