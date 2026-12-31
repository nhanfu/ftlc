int f(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        if (i < 3) {
            if (i < 3) s += 2;
            else s += 100;
        }
    }
    return s;
}
int main(void) { return f(6); }
