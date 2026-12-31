long g(long a, long b) {
    long x = a > 0 ? 1 : 0;
    long y = b * 7;
    if (x)
        return y + 1;
    return y - 1;
}
int main(void) { return (int)g(3, 4); }
