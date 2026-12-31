int g(int a, int c, int b) {
    int x;
    if (a > 0) x = 1;
    else if (c > 0) x = 0;
    else x = 1;
    long w = (long)x;
    if (w) return b + 3;
    return b - 3;
}
int main(void) { return g(3, 4, 5); }
