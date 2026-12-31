int mixed(int a, int b, long c, long d, unsigned e, unsigned f) {
    int r1;
    long r2;
    unsigned r3;
    int k = 0;
    if (__builtin_mul_overflow(a, b, &r1)) k += 1;
    if (__builtin_sub_overflow(c, d, &r2)) k += 2;
    if (__builtin_add_overflow(e, f, &r3)) k += 4;
    return k + r1 + (int)r2 + (int)r3;
}
int main(void) { return mixed(6, 7, 9L, 3L, 1u, 2u) & 127; }
