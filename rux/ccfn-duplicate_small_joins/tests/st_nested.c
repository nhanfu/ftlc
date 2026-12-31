int nest(int a, int b, int c) {
    int x;
    if (a) {
        if (b) x = 1; else x = 2;
    } else {
        if (c) x = 3; else x = 4;
    }
    return x + a;
}
int main(void) { return nest(1, 0, 1); }
