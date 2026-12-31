int mul8u(unsigned char a, unsigned char b) {
    unsigned char r;
    if (__builtin_mul_overflow(a, b, &r)) return 1;
    return r;
}
int main(void) { return mul8u(16, 15) & 127; }
