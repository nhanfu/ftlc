int f(int x) {
    if (x > 2) {
        if (x > 5) {
            if (x > 2) return 1;
            return 2;
        }
        if (x > 2) return 3;
    }
    return 4;
}
int main(void) { return f(7); }
