int g(int a, int c, int b) {
    int x;
    if (a > 0) x = 2;
    else if (c > 0) x = 7;
    else x = 2;
    if (x == 2) return b + 1;
    return b - 1;
}
int main(void) { return g(3, 4, 5); }
