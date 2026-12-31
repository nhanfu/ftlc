int f(int x) {
    int y;
    if (x == 3) {
        y = x;
        x = 9;
        if (y == 3) return 1;
        if (x == 9) return 2;
    }
    return 0;
}
int main(void) { return f(3); }
