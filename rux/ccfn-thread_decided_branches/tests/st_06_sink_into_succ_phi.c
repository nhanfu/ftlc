int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 5;
    int r;
    if (x) r = y;
    else r = 3;
    return r + 1;
}
int main(void) { return g(3, 4); }
