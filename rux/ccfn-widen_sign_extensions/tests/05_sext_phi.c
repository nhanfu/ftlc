long g(int n) {
    int acc = 0;
    long r = 0;
    for (int i = 0; i < n; i++) {
        acc = acc + 3;
        r = r + acc;
    }
    return r;
}
int main(void) { return (int)g(5); }
