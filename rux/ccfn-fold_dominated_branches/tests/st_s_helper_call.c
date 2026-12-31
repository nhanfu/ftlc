int g(int v) { return v * 3; }
int f(int x) {
    if (x < 10) {
        int r = g(x);
        if (x < 10) return r;
        return 0;
    }
    if (x > 20) {
        if (x > 15) return g(1);
    }
    return 2;
}
int main(void) { return f(4); }
