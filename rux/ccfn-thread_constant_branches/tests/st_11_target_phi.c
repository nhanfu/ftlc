int g(int a, int b, int c) {
    int x = a ? 1 : 0;
    int r;
    if (x) r = b + c;
    else r = b - c;
    int q = (r > 3) ? r : 3;
    return q + x;
}
int main(void) { return g(3, 4, 5); }
