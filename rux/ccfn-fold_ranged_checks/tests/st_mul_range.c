int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 10; i++) {
        int m = i * 4;
        if (m < 100) s += 1;
        if (m >= 0) s += 2;
        if (m < 30) s += 4;
    }
    return s + n;
}
int main(void) { return f(ext()); }
