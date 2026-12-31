int h(int x) {
    if (x == 0) {
        if (x != 0) return 9;
        return 8;
    }
    return x;
}
int f(int x) {
    if (x > 2) {
        if (x > 1) return h(x);
    }
    return 0;
}
int main(void) { return f(5); }
