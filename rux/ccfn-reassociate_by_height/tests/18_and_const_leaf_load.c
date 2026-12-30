unsigned long f(unsigned long *p, unsigned long a, unsigned long b, unsigned long c) {
    return (p[0] & 3) & a & b & c;
}
unsigned long g[2] = {5, 6};
int main(void) { return f(g, 3, 4, 5) & 0xff; }
