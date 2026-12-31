int one(int c, int a) {
    int x;
    if (c) x = a; else x = a + 2;
    return x * 2;
}
int two(int c, int a) {
    int y;
    if (c) y = a - 1; else y = a - 3;
    return y;
}
int main(void) { return one(1, 2) + two(0, 4); }
