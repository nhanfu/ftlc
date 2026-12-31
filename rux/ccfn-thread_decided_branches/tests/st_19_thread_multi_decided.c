int g(int a, int c, int d) {
    int x;
    if (a > 0) x = 1;
    else if (c > 0) x = 0;
    else if (d > 0) x = 1;
    else x = 0;
    if (x) return 11;
    return 22;
}
int main(void) { return g(3, 4, 5); }
