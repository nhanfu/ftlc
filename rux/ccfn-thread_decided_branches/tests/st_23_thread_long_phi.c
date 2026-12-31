long g(long a, long c) {
    long x;
    if (a > 0) x = 0x100000000L;
    else if (c > 0) x = 2L;
    else x = 0x100000000L;
    if (x == 0x100000000L) return a + 1;
    return a - 1;
}
int main(void) { return (int)g(3, 4); }
