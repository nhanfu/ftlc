int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 10; i++) {
        if (i < 100) s += 1;
        if (i >= 10) s += 5;
        if (i != 20) s += 2;
    }
    return s + n;
}
int main(void) { return f(ext()); }
