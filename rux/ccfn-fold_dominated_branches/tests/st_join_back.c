int f(int x) {
    int r = 0;
    if (x > 4) {
        if (x > 4) r = 7;
        r = r + 1;
    }
    return r + x;
}
int main(void) { return f(9); }
