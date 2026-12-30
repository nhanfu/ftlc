int f(int a, int b, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        int t = a * b;
        s += t + i;
    }
    return s;
}
int main(void) { return f(1, 2, 3); }
