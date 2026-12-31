int f(int x, int y) {
    if (y >= 0) {
        if (y > 3) return y >> 2;
        if (y < 0) return 7;
        return (y << 1) >> 31;
    }
    return x >> 1;
}
int main(void) { return f(-8, 5); }
