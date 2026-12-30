void f(int *a, int n) {
    int i = 2;
    do {
        a[i] = a[i - 2] + a[i - 1];
        i++;
    } while (i < n);
}
int main(void) { int a[16] = {1, 1}; f(a, 16); return a[15]; }
