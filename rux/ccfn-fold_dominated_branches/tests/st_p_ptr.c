int f(int *p, int x) {
    int a = *p;
    if (p != 0) {
        if (p) return a + x;
        return 1;
    }
    return 2;
}
int main(void) { int v = 4; return f(&v, 3); }
