int f(int c, int a, int b) {
    int x;
    if (c) { } else { }
    if (c) x = a; else x = b;
    return x;
}
int main(void) { return f(1, 2, 3); }
