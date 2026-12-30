int f(int x, int y) {
    if (x == 0 && y == 0) {
        if (x == 0 || y == 0) return 5;
    }
    return 2;
}
int main(void) { return f(0, 0); }
