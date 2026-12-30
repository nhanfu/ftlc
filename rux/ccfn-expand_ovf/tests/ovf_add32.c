int add32(int a, int b, int *out) {
    int r;
    if (__builtin_add_overflow(a, b, &r)) return -1;
    *out = r;
    return 0;
}
int main(void) { int r = 0; return add32(1, 2, &r) + r; }
