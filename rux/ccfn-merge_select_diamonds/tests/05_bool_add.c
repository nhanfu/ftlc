int f(int a, int b, int c) {
    return a + (b && c) + (b || c);
}
int main(void) { return f(1, 2, 1); }
