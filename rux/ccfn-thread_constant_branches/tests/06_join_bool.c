int g(int a, int b) {
    int t = (a > 0) && (b > 0);
    int r = t ? b : a;
    if (t)
        return r + 1;
    return r * 3;
}
int main(void) { return g(3, 4); }
