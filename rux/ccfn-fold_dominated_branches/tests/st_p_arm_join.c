int f(int x) {
    int r;
    if (x == 2) r = 10;
    else r = 20;
    if (x == 2) {
        r += 1;
        if (x == 2) r += 2;
    }
    return r;
}
int main(void) { return f(2); }
