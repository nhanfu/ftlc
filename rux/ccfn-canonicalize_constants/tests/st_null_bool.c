int f(int *p, _Bool q) {
    int *z = 0;
    _Bool t = 1;
    if (p == 0)
        return 1;
    if (q == 1)
        return t + (z == 0);
    return (p != z) + 1;
}
int main(void) { return f(0, 1); }
