int k(int a) {
    int r = 0;
    if (a) r = 5;
    else r = 7;
    while (a > 10) { a = a - 3; }
    return r + a;
}
int main(void) { return k(4) + k(12); }
