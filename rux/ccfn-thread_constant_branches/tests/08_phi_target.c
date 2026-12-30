int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = 0;
    if (x) y = 10; else y = b;
    return y + 2;
}
int main(void) { return g(3, 4); }
