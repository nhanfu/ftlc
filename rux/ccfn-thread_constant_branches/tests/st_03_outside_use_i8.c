int g(int a, int b) {
    char c = (char)(b + 3);
    int x = a ? 1 : 0;
    if (x)
        return c + 2;
    return c - 2;
}
int main(void) { return g(3, 4); }
