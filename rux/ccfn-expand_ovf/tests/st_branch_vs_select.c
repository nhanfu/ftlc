int as_branch(int a, int b) {
    int r;
    if (__builtin_add_overflow(a, b, &r)) return -1;
    return r;
}
int as_select(int a, int b) {
    int r = 0;
    int o = __builtin_add_overflow(a, b, &r);
    return o ? -1 : r;
}
int as_flag(long a, long b) {
    long r;
    return __builtin_sub_overflow(a, b, &r) ? 1 : 0;
}
int main(void) { return (as_branch(1, 2) + as_select(3, 4) + as_flag(5, 6)) & 127; }
