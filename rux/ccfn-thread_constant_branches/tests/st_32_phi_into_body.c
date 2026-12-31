int g(int a, int b) {
    int x;
    if (a) x = 0;
    else x = b;
    int z = x + 1;
    if (x) return z * 2;
    return z;
}
int main(void) { return g(0, 4); }
