int f(int x) {
    if (x == 3) {
        if (x < 5) return 1;
        return 2;
    }
    return 0;
}
int main(void) { return f(3); }
