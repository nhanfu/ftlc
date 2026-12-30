long f(long *p, long a, long b, long c, long d) {
    return (a | 5) | b | c | (p[1] | 16) | d;
}
long g[2] = {5, 6};
int main(void) { return f(g, 3, 4, 5, 6) & 0xff; }
