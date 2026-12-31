int f(int x) {
    if (x > 100) {
        return 42;
    }
    if (0) {
        x = 42 + 5;
    }
    return x + 42;
}
int main(void) { return f(1); }
