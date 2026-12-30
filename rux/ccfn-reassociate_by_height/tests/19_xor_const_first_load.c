long f(long *p, long a, long b, long c) {
    return p[0] ^ 3 ^ a ^ b ^ c;
}
long g[2] = {5, 6};
int main(void) { return f(g, 3, 4, 5) & 0xff; }
