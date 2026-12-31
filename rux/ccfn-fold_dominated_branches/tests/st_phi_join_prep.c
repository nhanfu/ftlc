int f(int x) {
    int v;
    if (x < 5) v = x;
    else v = 9;
    if (v < 10) return 1;
    return 2;
}
int main(void) { return f(3); }
