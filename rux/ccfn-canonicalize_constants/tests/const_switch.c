int f(int x, int y) {
    int r = 0;
    switch (x) {
    case 0: r = y + 5; break;
    case 1: r = y * 5; break;
    case 2: r = y - 5; break;
    default: r = 5; break;
    }
    if (y > 5)
        r = r + 5;
    return r;
}
int main(void) { return f(2, 9); }
