int w2(int n, int a) {
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (a & i) x = x + 1; else x = x + 2;
        if (x > 5) continue;
        x = x * 2;
    }
    return x;
}
int main(void) { return w2(7, 3); }
