int count(int *a, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        if (i + 1 >= n) break;
        s += a[i + 1] - a[i];
    }
    return s;
}

int main(void) { int a[16]; for (int i = 0; i < 16; i++) a[i] = i * i; return count(a, 12); }
