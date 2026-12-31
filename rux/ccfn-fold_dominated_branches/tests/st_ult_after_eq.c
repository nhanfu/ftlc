int f(unsigned x) {
    if (x == 3u) {
        if (x < 5u) return 1;
        return 2;
    }
    if (x <= 2u) {
        if (x < 3u) return 4;
    }
    return 0;
}
int main(void) { return f(3u); }
