int f(int x) {
    if (x >= 2 && x <= 8) {
        if (x >= 0 && x < 10) return 1;
        return 2;
    }
    return 0;
}
int main(void) { return f(5); }
