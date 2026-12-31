int g(int a, int b) {
    int x = a ? 1 : 0;
    if (x) {
        return b + 1;
    }
    while (b > 100) { b = b / 2; }
    return b - 1;
}
int main(void) { return g(3, 4); }
