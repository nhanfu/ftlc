int f(int a, int b, int n, int m) {
    int x = a, y = a;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            x = b;
            y = b;
        }
    }
    return x * 3 + y;
}
int main(void) { return f(1, 2, 3, 4); }
