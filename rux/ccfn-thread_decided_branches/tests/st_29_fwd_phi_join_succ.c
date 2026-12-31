int g(int a, int c) {
    int x;
    if (a > 0) x = c;
    else x = 0;
    int r;
    if (x) r = 5;
    else r = 6;
    return r + c;
}
int main(void) { return g(3, 4); }
