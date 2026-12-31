long walk(long start, int n) {
    long x = start;
    for (int i = 0; i < n; i++) {
        long r;
        if (__builtin_sub_overflow(x, 3L, &r)) return -9;
        x = r;
    }
    return x;
}
int main(void) { return (int)(walk(10, 3) & 127); }
