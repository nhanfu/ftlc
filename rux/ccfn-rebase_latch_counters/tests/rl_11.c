int dw4(int *a, int n) {
    int s = 0;
    int i = 0;
    do {
        if (a[i] > 3) s += i;
        i += 2;
    } while (i + 5 < n);
    return s;
}
int main(void) { int a[32]; for (int i = 0; i < 32; i++) a[i] = i; return dw4(a, 20); }
