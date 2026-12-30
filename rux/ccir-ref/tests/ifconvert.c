int ifconvert(int x, int a, int b) {
    int r;
    if (x) r = a + b;
    else r = a - b;
    return r;
}
int main(void) { return ifconvert(1, 2, 3); }
