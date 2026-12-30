long g(int n, int m, long k) {
    long s = 0; long j = 0; long h = 0; int i = 0; int r = 0;
    do { j++; h += 2; s += (j + h) * k; i++; r += 2; } while (i < n && r < m);
    return s;
}
int main(void) { return (int)g(10, 30, 2); }
