long sub64(long a, long b, long *out) {
    long r;
    if (__builtin_sub_overflow(a, b, &r)) return -1;
    *out = r;
    return 0;
}
int main(void) { long r = 0; return (int)sub64(5, 3, &r) + (int)r; }
