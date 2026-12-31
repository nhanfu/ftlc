int ext(void);
int f(int n) {
    int s = 0;
    if (n > 3) {
        for (int i = 3; i < n; i++) {
            if (i > 2) s += 1;
            if (i <= 2) s += 9;
            if (i < 3) s += 4;
        }
    }
    return s;
}
int main(void) { return f(ext()); }
