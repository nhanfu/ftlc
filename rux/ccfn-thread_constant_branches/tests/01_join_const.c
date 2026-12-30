int g(int a, int b) {
    int x = a ? 1 : 0;
    if (x)
        return b + 1;
    return b * 2;
}
int main(void) { return g(3, 4); }
