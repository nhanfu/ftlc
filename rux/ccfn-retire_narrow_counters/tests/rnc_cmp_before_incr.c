long g(int n, long k) {
    long s = 0; long j = 0; int i = 0;
    do { i++; s += (i < n); j++; s += j * k; } while (i < n);
    return s;
}
int main(void) { return (int)g(10, 2); }
