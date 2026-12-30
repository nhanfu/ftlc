long g(int n, long k) {
    long s = 7; long j = 3; int i = 3;
    do { j += 2; s += j * k; i += 2; } while (i < n);
    return s;
}
int main(void) { return (int)g(20, 5); }
