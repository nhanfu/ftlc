int g(int a, int c, int b) {
    int x;
    if (a > 0) x = 1;
    else if (c > 0) x = 0;
    else x = 1;
    int y = b * 2;
    if (x) return y + 1;
    return y - 1;
}
int main(void) { return g(3, 4, 5); }
