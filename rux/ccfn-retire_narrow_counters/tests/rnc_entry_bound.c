long g(int n, long k) {
    long s = 0; long j = 0; int i = 0;
    int m = n * 2;
    do { j++; s += j * k; i++; } while (i < m);
    return s;
}
int main(void) { return (int)g(10, 2); }
