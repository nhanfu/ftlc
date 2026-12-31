int f(int x) {
    switch (x) {
    case 4:
        if (x > 3) return 1;
        return 2;
    case 9:
        if (x == 9) return 3;
        return 4;
    default:
        if (x == 4) return 5;
        if (x < 4) return 6;
        return 7;
    }
}
int main(void) { return f(4); }
