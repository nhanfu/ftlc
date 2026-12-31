int f(int x) {
    if (x < 3 || x > 7) {
        if (x == 5) return 1;
        return 2;
    }
    if (x >= 3 && x <= 7) {
        if (x != 5) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(4); }
