int g(int a, int c) {
    int x;
    if (a > 0) x = 1;
    else if (c > 0) x = 0;
    else x = 1;
    if (x) return 5;
    return 6;
}
int main(void) { return g(3, 4); }
