int f(int a, int b, int n) {
    int x = a, y = a, u = 0, v = 0;
    while (n > 0) {
        x = b;
        y = b;
        u = x;
        v = y;
        n--;
    }
    return u + v + x;
}
int main(void) { return f(1, 2, 3); }
