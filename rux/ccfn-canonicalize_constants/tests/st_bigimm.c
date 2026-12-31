long f(long x) {
    long a = x ^ 0x7fffffffffffffffL;
    long b = x & 4294967296L;
    long c = x | (-9223372036854775807L - 1);
    long d = x + 4294967296L;
    return a + b + c + d + 0x7fffffffffffffffL + 4294967296L;
}
int main(void) { return (int)f(5); }
