int g(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        int f = i & 1;
        if (f) s += 2; else s -= 1;
    }
    return s;
}
int main(void) { return g(7); }
