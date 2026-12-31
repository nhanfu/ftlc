int sub16u(unsigned short a, unsigned short b, unsigned short *out) {
    unsigned short r;
    if (__builtin_sub_overflow(a, b, &r)) return -1;
    *out = r;
    return 0;
}
int main(void) { unsigned short r = 0; return sub16u(9, 4, &r) + r; }
