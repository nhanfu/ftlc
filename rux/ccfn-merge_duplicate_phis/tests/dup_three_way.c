int f(int a, int n) {
    int x = a, y = a, z = a;
    while (n) {
        x = n;
        y = n;
        z = n;
        n--;
    }
    return x + y + z;
}
int main(void) { return f(1, 3); }
