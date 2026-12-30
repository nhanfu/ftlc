int g(int a, int b) {
    int f = (a < 5);
    int h = (b == 3);
    int k = f && h;
    if (k) return a;
    return b;
}
int main(void) { return g(3, 4); }
