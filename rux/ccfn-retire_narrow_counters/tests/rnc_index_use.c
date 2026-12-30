long g(int n, long k) {
    long a[64]; long s = 0; long j = 0; int i = 0;
    do { j++; a[i & 63] = j * k; s += a[i & 63]; i++; } while (i < n);
    return s;
}
int main(void) { return (int)g(10, 2); }
