int ext(void);
int f(int n) {
    int s = 0;
    if (n > 7) {
        for (int i = 7; i < n; i++) {
            if (i == 5) s += 1;
            if (i != 5) s += 2;
            if (i == 7) s += 3;
        }
    }
    return s;
}
int main(void) { return f(ext()); }
