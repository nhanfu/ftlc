unsigned g(unsigned a, unsigned c) {
    unsigned x;
    if (a > 4u) x = 0xFFFFFFFFu;
    else if (c > 4u) x = 3u;
    else x = 0xFFFFFFFFu;
    if (x > 100u) return 1u;
    return 2u;
}
int main(void) { return (int)g(3u, 4u); }
