int prod_loop(int n) {
    int p = 1;
    for (int i = 1; i <= n; i++) {
        int r;
        if (__builtin_mul_overflow(p, i, &r)) return -1;
        p = r;
    }
    return p;
}
int main(void) { return prod_loop(5) & 127; }
