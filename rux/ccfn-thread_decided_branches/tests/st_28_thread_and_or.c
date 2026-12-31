int g(int a, int c, int b) {
    int x;
    if (a > 0) x = 1;
    else x = 0;
    int y;
    if (x && c > 0) y = 4;
    else y = 9;
    if (y == 4) return b + 2;
    return b - 2;
}
int main(void) { return g(3, 4, 5); }
