int f(int c, int a, int b, int d) {
    int x = a * b;
    int y;
    if (c) y = x; else y = d;
    return y;
}
int main(void) { return f(1, 2, 3, 4); }
