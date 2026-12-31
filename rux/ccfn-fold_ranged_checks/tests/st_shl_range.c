int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 6; i++) {
        int m = i << 3;
        if (m < 60) s += 1;
        if (m <= 40) s += 2;
    }
    return s + n;
}
int main(void) { return f(ext()); }
