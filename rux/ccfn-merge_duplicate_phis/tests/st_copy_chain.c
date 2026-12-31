int f(int a, int b, int n) {
    int x = a, y = a, z = a;
    while (n > 0) {
        x = b;
        y = x;
        z = y;
        n--;
    }
    return x + y + z;
}
int main(void) { return f(1, 2, 3); }
