int mul32(int a, int b) {
    int r;
    return __builtin_mul_overflow(a, b, &r) ? 0 : r;
}
int main(void) { return mul32(6, 7) & 127; }
