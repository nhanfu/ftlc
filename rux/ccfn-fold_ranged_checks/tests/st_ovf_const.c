int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 6; i++) {
        int t = __builtin_add_overflow_p(i, 3, 0) ? 1 : 0;
        s += t;
    }
    return s + n;
}
int main(void) { return f(ext()); }
