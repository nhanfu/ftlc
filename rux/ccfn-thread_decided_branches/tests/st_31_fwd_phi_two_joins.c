int g(int a, int c, int d) {
    int x;
    if (a > 0) x = c;
    else x = d;
    int r;
    if (x) r = 5;
    else r = 6;
    int q;
    if (r > 5) q = r + 1;
    else q = c;
    return q + d;
}
int main(void) { return g(3, 4, 5); }
