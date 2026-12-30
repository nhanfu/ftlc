long sum(int *a, int n) {
    long s = 0;
    for (int i = 0; i < n; i++)
        s += a[i];
    return s;
}
int main(void) { int a[4] = {1, 2, 3, 4}; return (int)sum(a, 4); }
