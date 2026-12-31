long g(int a, long b) {
    long k = (long)b * 5;
    int x = a ? 1 : 0;
    if (x)
        return k + 2;
    return k - 2;
}
int main(void) { return (int)g(3, 4); }
