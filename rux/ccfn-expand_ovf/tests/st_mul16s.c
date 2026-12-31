int mul16s(short a, short b) {
    short r;
    if (__builtin_mul_overflow(a, b, &r)) return 1;
    return r;
}
int main(void) { return mul16s(300, 7) & 127; }
