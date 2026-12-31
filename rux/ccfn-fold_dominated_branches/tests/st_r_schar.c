int f(signed char c) {
    if (c < -3) {
        if (c < 0) return 1;
        return 2;
    }
    if (c >= 5) {
        if (c > 4) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(-7); }
