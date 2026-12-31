int ext(void);
int f(int n) {
    int s = 0;
    int i = 0;
    if (n > 0) {
        while (i < n) {
            if (i < n) s += 4;
            i++;
        }
        if (i < n) s += 1;
        if (i >= n) s += 2;
    }
    return s;
}
int main(void) { return f(ext()); }
