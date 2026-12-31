int f(int a, int n) {
    int x = a, y = a, z = a, w = a + 1;
    while (n > 0) {
        x = x + 1;
        y = y + 1;
        z = x;
        w = w + 1;
        n--;
    }
    return x + y + z + w;
}
int main(void) { return f(1, 4); }
