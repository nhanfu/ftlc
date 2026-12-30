int g(int a, int b, int c) {
    int x = 0;
    if (a)
        x = 1;
    if (b)
        x = x + 4;
    if (x == 1)
        return c;
    return c + x;
}
int main(void) { return g(3, 4, 5); }
