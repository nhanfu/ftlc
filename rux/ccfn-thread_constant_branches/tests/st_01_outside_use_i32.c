int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 3;
    if (x)
        return y + 1;
    return y - b;
}
int main(void) { return g(3, 4); }
