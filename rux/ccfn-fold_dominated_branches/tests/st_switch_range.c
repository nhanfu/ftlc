int f(int x) {
    switch (x) {
    case 1:
        if (x < 4) return 5;
        return 6;
    case 2:
        if (x == 2) return 7;
        return 8;
    default:
        return 0;
    }
}
int main(void) { return f(2); }
