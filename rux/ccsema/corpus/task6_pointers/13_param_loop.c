int f(int *p, int n) {
    int i;
    int s = 0;
    for (i = 0; i < n; i++)
        s += p[i];
    return s;
}
int main(void) { int a[3]; a[0] = 1; a[1] = 2; a[2] = 3; return f(a, 3); }
