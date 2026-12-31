int g(int a, int b, int c) {
    int p = a > 0;
    int q = c > 0;
    int r = (p || q) && b;
    int t = b + 3;
    if (r) return t;
    return t * 2;
}
int main(void) { return g(3, 4, 5); }
