int f(int x) {
    if (x >= 0) {
        int y = x / 4;
        if (y >= 0) return y % 3;
        return 1;
    }
    if (x % 2 == 0) {
        if (x < 0) return 2;
        return 3;
    }
    return 4;
}
int main(void) { return f(9); }
