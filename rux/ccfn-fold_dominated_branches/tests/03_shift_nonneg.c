int f(int x) {
    if (x >= 0) return x >> 31;
    return 1;
}
int main(void) { return f(5); }
