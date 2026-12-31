int f(unsigned u) {
    if (u < 5u) {
        if (u < 10u) return 1;
        return 2;
    }
    if (u > 7u) {
        if (u >= 8u) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(3u); }
