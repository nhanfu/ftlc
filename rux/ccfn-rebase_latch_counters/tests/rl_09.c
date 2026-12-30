int dw2(int *p, int n) {
    int i = 0;
    int c = 0;
    do {
        p[i] = i + c;
        c ^= p[i];
        i++;
    } while (i + 2 != n);
    return c;
}
int main(void) { int p[32]; return dw2(p, 20); }
