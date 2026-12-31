int g(int a, int b) {
    int x = a ? 0 : 1;
    int y = b + a;
    if (x)
        return y + 1;
    return y - 1;
}
int main(void) { return g(3, 4); }
