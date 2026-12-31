int f(int x) {
    return (x + 3 == x) + (x + 0 != x) * 2 + (x - 5 == x) * 4;
}
int main(void) { return f(3) & 255; }
