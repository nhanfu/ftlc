int g(int a, int b) {
    int x = a ? 1 : 0;
    int q = b / 3;
    if (x)
        return q + 1;
    return q - 1;
}
int main(void) { return g(3, 4); }
