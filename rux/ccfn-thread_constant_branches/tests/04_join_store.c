int g(int a, int b) {
    int x = 0;
    if (a)
        x = 1;
    int y = b * 5;
    if (x)
        return y + 2;
    return y - 2;
}
int main(void) { return g(3, 4); }
