long f15(long n, long c) {
    int t[2];
    t[0] = 2;
    long s = 0;
    long i;
    for (i = 0; i < n; i++) {
        if (c > i) {
            s += 1;
            continue;
        }
        long x = *(long *)t;
        if (x == i) {
            break;
        }
        s += x;
    }
    return s;
}
int main(void) { return (int)f15(5, 2); }
