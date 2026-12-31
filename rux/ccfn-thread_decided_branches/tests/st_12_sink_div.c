int g(int a, int b, int c) {
    int x = a ? 1 : 0;
    int q = b / c;
    if (x)
        return q + 2;
    return q - 2;
}
int main(void) { return g(3, 4, 2); }
