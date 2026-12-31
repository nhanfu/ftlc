int f(unsigned u) {
    if (u < 3u) {
        if (u < 2u) return 1;
        return 2;
    }
    if (u >= 0u) {
        if (u < 0u) return 5;
        return 3;
    }
    return 4;
}
int main(void) { return f(1u); }
