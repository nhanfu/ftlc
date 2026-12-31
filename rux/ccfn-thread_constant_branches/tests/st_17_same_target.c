int g(int a, int b) {
    int x = a ? 1 : 0;
    int r = b + 1;
    if (x) {
        if (r) return r;
        return 0;
    }
    return r;
}
int main(void) { return g(3, 4); }
