int f(int a, int b, int n) {
    int x = a, y = a;
    while (n > 0) {
        x = b;
        y = b;
        n--;
    }
    return x + y;
}
int main(void) { return f(1, 2, 3); }
