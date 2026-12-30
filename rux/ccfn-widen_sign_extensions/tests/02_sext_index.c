int get(int *a, int i) {
    return a[(long)i];
}
long walk(int *a, int n) {
    long s = 0;
    for (int i = 0; i < n; i++)
        s += a[i] * (long)i;
    return s;
}
int main(void) { int a[4] = {1, 2, 3, 4}; return (int)walk(a, 4) + get(a, 1); }
