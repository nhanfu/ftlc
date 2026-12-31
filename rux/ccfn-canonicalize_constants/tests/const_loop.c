int f(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        s = s + 100;
        if (i & 1)
            s = s ^ 100;
    }
    return s * 100;
}
int main(void) { return f(9); }
