int f(int x) {
    if (x < 10) {
        if (x < 10) return 1;
        return 2;
    }
    return 0;
}
int main(void) { return f(3); }
