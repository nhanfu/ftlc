int f(int c, int a) {
    int five = 5, seven = 7;
    int x;
    if (c) x = five; else x = seven;
    return a + x;
}
int main(void) { return f(1, 2); }
