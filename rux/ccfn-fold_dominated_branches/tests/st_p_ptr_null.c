int f(int *p) {
    if (p == 0) return -1;
    if (p) return *p;
    return 0;
}
int main(void) { int v = 6; return f(&v); }
