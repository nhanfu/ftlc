int g(int a, long b) {
    unsigned long v = a ? 18446744073709551615UL : 0UL;
    if (v > 5UL)
        return (int)b + 1;
    return (int)b - 1;
}
int main(void) { return g(3, 4); }
