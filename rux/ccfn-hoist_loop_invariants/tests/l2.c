long g(long *p, long n) {
    long s = 0;
    for (long i = 0; i < n; i++)
        s += p[0] * 3 + i;
    return s;
}
int main(void) { long v = 0; return (int)g(&v, 4); }
