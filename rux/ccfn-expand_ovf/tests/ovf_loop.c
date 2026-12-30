int sum_checked(const int *v, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        int t;
        if (__builtin_add_overflow(s, v[i], &t)) return -1;
        s = t;
    }
    return s;
}
int main(void) { int v[3] = {1, 2, 3}; return sum_checked(v, 3); }
