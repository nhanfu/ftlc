int g(int x) {
    int y = x * 3;
    if (x > 0) {
        y = y + 1;
    }
    return y;
}
int main(void) { return g(2); }
