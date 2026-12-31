int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 12; i++) {
        s += i % 16;
        s += i / 4;
    }
    return s + n;
}
int main(void) { return f(ext()); }
