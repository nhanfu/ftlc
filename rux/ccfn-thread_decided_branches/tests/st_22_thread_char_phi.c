int g(int a, int c) {
    signed char x;
    if (a > 0) x = -3;
    else if (c > 0) x = 3;
    else x = -3;
    if (x < 0) return 4;
    return 5;
}
int main(void) { return g(3, 4); }
