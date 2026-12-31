int w5(int n, int a) {
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (a & i) { x = x + 1; } else { x = x + 2; }
        if (x > 5) { x = x - 4; continue; }
        x = x + i;
    }
    return x;
}
int main(void) { return w5(7, 3); }
