int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 5;
    int z = y + 3;
    if (x)
        return z + 2;
    return z - 2;
}
int main(void) { return g(3, 4); }
