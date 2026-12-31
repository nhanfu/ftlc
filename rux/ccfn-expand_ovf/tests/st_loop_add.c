int loop_sum(const int *v, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        int r;
        if (__builtin_add_overflow(s, v[i], &r)) return -1;
        s = r;
    }
    return s;
}
int main(void) { int v[4] = {1, 2, 3, 4}; return loop_sum(v, 4) & 127; }
