int g(int a, int c) {
    int x;
    if (a > 0) x = 1;
    else if (c > 0) x = 0;
    else x = 1;
    int r;
    if (x) r = 4;
    else r = c;
    return r;
}
int main(void) { return g(3, 4); }
