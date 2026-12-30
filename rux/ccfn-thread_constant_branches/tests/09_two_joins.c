int g(int a, int b, int c) {
    int x = a ? 1 : 0;
    int r = c;
    if (x) r = r + 1;
    int z = b ? 0 : 1;
    if (z) return r + b;
    return r - b;
}
int main(void) { return g(3, 4, 5); }
