int m(int n) {
    int acc[3];
    int i;
    acc[0] = 0;
    for (i = 0; i < n; i++) {
        acc[1] = i;
        acc[2] = i * 2;
    }
    return acc[0];
}
int main(void) { return m(5); }
