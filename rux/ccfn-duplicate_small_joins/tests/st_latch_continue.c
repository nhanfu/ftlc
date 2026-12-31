int w1(int n, int a) {
    int x = 0;
    int i = 0;
    while (i < n) {
        if (a & i) x = x + 1; else x = x + 2;
        if (x > 5) { i = i + 1; continue; }
        i = i + 2;
    }
    return x;
}
int main(void) { return w1(7, 3); }
