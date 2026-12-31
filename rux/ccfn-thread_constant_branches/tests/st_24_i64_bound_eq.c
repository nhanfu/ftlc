long g(int a, long b) {
    long v = a ? 0x7fffffffffffffffL : -1L;
    if (v == 0x7fffffffffffffffL)
        return b + 1;
    return b - 1;
}
int main(void) { return (int)g(3, 4); }
