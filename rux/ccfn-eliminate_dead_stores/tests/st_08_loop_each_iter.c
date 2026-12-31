int s8(int n) {
    int acc[2];
    int i;
    acc[0] = 0;
    for (i = 0; i < n; i++) {
        acc[0] = i;
        acc[0] = i + 1;
    }
    return acc[0];
}
int main(void) { return s8(4); }
