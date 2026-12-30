long f(long *p, long a, long b, long c) {
    return p[0] + a + b + c;
}
long g[4] = {1, 2, 3, 4};
int main(void) { return f(g, 3, 4, 5); }
