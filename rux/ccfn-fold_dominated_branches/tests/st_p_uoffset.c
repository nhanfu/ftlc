int f(unsigned x) {
    if (x + 1u < 4u) {
        if (x < 3u) return 1;
        return 2;
    }
    if (x - 2u <= 1u) {
        if (x <= 3u) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(2u); }
