int f(unsigned x, int y) {
    unsigned v;
    if (y) {
        if (x < 3u) v = x;
        else v = 2u;
    } else v = 1u;
    if (v < 3u) return 1;
    return 0;
}
int main(void) { return f(1u, 1); }
