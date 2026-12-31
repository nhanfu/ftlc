int f(int x) {
    if (x == -2147483647 - 1) {
        if (x < 0) return 1;
        return 2;
    }
    if (x < -2147483647 - 1) return 3;
    return 0;
}
int main(void) { return f(-2147483647 - 1); }
