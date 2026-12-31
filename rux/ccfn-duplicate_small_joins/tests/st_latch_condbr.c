int fd(int n, int a) {
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (i & 1) { x = x + a; continue; }
        x = x - a;
    }
    return x;
}
int main(void) { return fd(6, 3); }
