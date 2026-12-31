int f(int x) {
    return (x == x) + (x < x) * 2 + (x <= x) * 4 + (x >= x) * 8 + (x != x) * 16;
}
int main(void) { return f(3) & 255; }
