int f(int x) {
    unsigned u = (unsigned)x;
    if (x < 0) {
        if (u > 10u) return 1;
        return 2;
    }
    if (u < 4u) {
        if (x < 4) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(-2); }
