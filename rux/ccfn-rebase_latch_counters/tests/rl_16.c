int down(char *a, int n) {
    int s = 0;
    int i = 0;
    do {
        s += a[i];
        i += 2;
    } while (i + 1 < n);
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return down(a, 20); }
