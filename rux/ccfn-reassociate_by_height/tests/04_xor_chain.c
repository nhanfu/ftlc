long f(long a, long b, long c, long d, long e) {
    return (d * e) ^ a ^ b ^ c;
}
int main(void) { return f(3, 4, 5, 6, 7); }
