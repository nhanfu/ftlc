int lm1(int n, int a) {
    int i = 0;
    int x = 0;
    while (i < n) {
        if (a & i) x = x + 1; else x = x + 2;
        if (x > 5) { i = i + 1; continue; }
        i = i + 2;
    }
    return x;
}
int lm2(int n) {
    int y = 0;
    for (int k = 0; k < n; k++) {
        if (k & 1) y = y - 3; else y = y + 4;
    }
    return y;
}
int main(void) { return lm1(7, 3) + lm2(5); }
