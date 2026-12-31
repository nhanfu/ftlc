int g(int a, int b) {
    int x = a ? 1 : 0;
    int n = !x;
    int y = b * 5;
    if (n ^ 1)
        return y + 2;
    return y - 2;
}
int main(void) { return g(3, 4); }
