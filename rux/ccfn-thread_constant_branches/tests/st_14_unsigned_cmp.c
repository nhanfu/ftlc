unsigned g(unsigned a, unsigned b) {
    unsigned x = a > 4u ? 0xFFFFFFFFu : 1u;
    if (x < 5u)
        return b + 1u;
    return b - 1u;
}
int main(void) { return (int)g(3u, 4u); }
