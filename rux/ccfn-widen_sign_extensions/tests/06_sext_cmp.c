int h(int a, int b) {
    long x = (long)a;
    long y = (long)b;
    if (x < y) return 1;
    return 0;
}
int main(void) { return h(1, 2); }
