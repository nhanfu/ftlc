int f(int a, int n) {
    int x = 0, y = 0;
    for (int i = 0; i < n; i++) {
        x = a;
        y = a;
    }
    return x * y;
}
int main(void) { return f(1, 3); }
