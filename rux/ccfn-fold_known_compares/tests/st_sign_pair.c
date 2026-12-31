int f(int x, int y) {
    return ((x < 0) == (y < 0)) + ((x >= 0) != (y >= 0)) * 2 + ((x < 0) != (y >= 0)) * 4;
}
int main(void) { return f(1, -2) & 255; }
