unsigned g(unsigned a, unsigned b) {
    unsigned x = a > 0u ? 0xFFFFFFFFu : 1u;
    if (x > 10u) return b + 1;
    return b;
}
int main(void) { return g(3, 4); }
