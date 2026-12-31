int add8s(signed char a, signed char b, signed char *out) {
    signed char r;
    if (__builtin_add_overflow(a, b, &r)) return -1;
    *out = r;
    return 0;
}
int main(void) { signed char r = 0; return add8s(100, 27, &r) + r; }
