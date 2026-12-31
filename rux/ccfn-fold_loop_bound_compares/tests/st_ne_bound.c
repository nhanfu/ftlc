int ext(void);
int f(int n) {
    int s = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (i != n) s += 1;
            if (i == n) s += 7;
        }
    }
    return s;
}
int main(void) { return f(ext()); }
