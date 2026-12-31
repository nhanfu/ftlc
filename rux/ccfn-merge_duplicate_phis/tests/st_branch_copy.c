int f(int c, int a, int b, int n) {
    int x = a, y = a;
    while (n > 0) {
        if (c > n) {
            x = b;
            y = b;
        } else {
            x = b;
            y = b;
        }
        n--;
    }
    return x * 3 + y;
}
int main(void) { return f(2, 1, 2, 3); }
