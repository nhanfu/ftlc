int g(int a, int b) {
    int t = a > 2;
    int u = t ? b : 4;
    if (t) return u + 1;
    return u * 2;
}
int main(void) { return g(3, 4); }
