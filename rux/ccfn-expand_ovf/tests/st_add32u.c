unsigned add32u(unsigned a, unsigned b, unsigned *out) {
    unsigned r;
    if (__builtin_add_overflow(a, b, &r)) return 1;
    *out = r;
    return 0;
}
int main(void) { unsigned r = 0; return (int)(add32u(4000000000u, 5u, &r) + r); }
