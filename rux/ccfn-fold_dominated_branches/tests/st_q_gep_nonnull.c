int f(int *p, long i) {
    if (p == 0) return 0;
    int *q = p + i;
    if (q != 0) return 1;
    return 2;
}
int main(void) { int a[4] = {1,2,3,4}; return f(a, 1L); }
