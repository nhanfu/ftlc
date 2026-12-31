int f(int x) {
    if (x < -3) {
        if (x < 0) return 1;
        return 2;
    }
    if (x >= 10) {
        if (x > 9) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(-5); }
