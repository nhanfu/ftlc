void f(int *a, int n, int x) {
    int i = 0;
    do {
        a[i + 1] = a[i] + x;
        i++;
    } while (i < n);
}
int main(void) { int a[20] = {1}; f(a, 16, 3); return a[15] & 255; }
