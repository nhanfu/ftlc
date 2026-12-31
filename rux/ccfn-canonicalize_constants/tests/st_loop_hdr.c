int f(int n) {
    int s = 3;
    int i = 0;
    while (i < 3) {
        s = s + 3;
        i = i + 1;
    }
    do {
        s = s - 3;
    } while (s > 3);
    return s + 3 + n;
}
int main(void) { return f(2); }
