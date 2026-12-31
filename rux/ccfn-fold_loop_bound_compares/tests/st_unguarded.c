int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        if (i < n) s += 1;
    }
    return s;
}
int main(void) { return f(ext()); }
