long g(unsigned n, long k) {
    long s = 0; long j = 0; unsigned i = 0;
    do { j++; s += j * k; i++; } while (i < n);
    return s;
}
int main(void) { return (int)g(10, 2); }
