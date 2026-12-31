int f(int x) {
    return ((x >> 31) == 0) + ((x >> 31) != 0) * 2 + ((x & (1 << 31)) == 0) * 4 + ((x & (1 << 31)) != 0) * 8;
}
int main(void) { return f(-7) & 255; }
