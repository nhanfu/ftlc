int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 20; i++) {
        int m = i & 7;
        if (m < 8) s += 1;
        if (m >= 0) s += 2;
        if (m > 7) s += 4;
    }
    return s + n;
}
int main(void) { return f(ext()); }
