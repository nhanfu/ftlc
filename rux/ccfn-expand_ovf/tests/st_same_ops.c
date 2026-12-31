int dbl(int a) {
    int r;
    if (__builtin_add_overflow(a, a, &r)) return -1;
    return r;
}
int sq(int a) {
    int r;
    if (__builtin_mul_overflow(a, a, &r)) return -1;
    return r;
}
long dbl64(long a) {
    long r;
    if (__builtin_sub_overflow(a, a, &r)) return -1;
    return r + 1;
}
int main(void) { return (dbl(21) + sq(3) + (int)dbl64(5)) & 127; }
