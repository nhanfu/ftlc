int f(int c, int a, int b) {
    int x = 0, y = 0;
    if (c) {
        x = a;
        y = a;
    } else {
        x = b;
        y = b;
    }
    return x ^ y;
}
int main(void) { return f(1, 2, 3); }
