int ext(void);
int f(int n, int m) {
    int s = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (m > 0) {
                for (int j = 0; j < m; j++) {
                    if (j < m) s += 2;
                    if (i < n) s += 1;
                }
            }
            if (i < n) s += 3;
        }
    }
    return s;
}
int main(void) { return f(ext(), ext()); }
