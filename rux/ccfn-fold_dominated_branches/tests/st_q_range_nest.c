int f(unsigned a, int b) {
    if (a > 100u) {
        if (a >= 50u) {
            if (a > 99u) return 1;
            return 2;
        }
        return 3;
    }
    if (b < -5) {
        if (b <= -6) return 4;
        return 5;
    }
    return 0;
}
int main(void) { return f(120u, -9); }
