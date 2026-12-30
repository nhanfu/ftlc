long g(int n, long k) {
    long s = 0;
    int a = 0;
    do {
        long j = 0; int b = 0;
        do { j++; s += j * k; b++; } while (b < n);
        a++;
    } while (a < n);
    return s;
}
int main(void) { return (int)g(4, 3); }
