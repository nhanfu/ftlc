int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 5;
    if (x)
        return y + 2;
    return y - 2;
}
int main(void) { return g(3, 4); }
