long const_mul(long a) {
    long r;
    if (__builtin_mul_overflow(3000000000L, 4L, &r)) return -1;
    return r + a;
}
int const_add(int a) {
    int r;
    if (__builtin_add_overflow(a, 2147483000, &r)) return -1;
    return r;
}
int main(void) { return (int)(const_mul(1) & 127) + const_add(5); }
