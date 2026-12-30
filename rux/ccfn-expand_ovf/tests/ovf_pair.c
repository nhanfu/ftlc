int sat_add(int a, int b) {
    int r;
    if (__builtin_add_overflow(a, b, &r)) return a > 0 ? 2147483647 : (-2147483647 - 1);
    return r;
}
long fold(long a, long b) {
    long r;
    return __builtin_sub_overflow(a, b, &r) ? 0 : r * 2;
}
int main(void) { return (sat_add(4, 5) + (int)fold(1, 2)) & 127; }
