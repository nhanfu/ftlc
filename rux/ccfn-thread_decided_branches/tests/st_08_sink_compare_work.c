int g(int a, int b) {
    int x = a ? 1 : 0;
    int t = b > 3;
    if (x)
        return t + 5;
    return t - 5;
}
int main(void) { return g(3, 4); }
