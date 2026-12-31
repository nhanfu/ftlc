int f(int x) {
    if (x == 1) return 10;
    else if (x == 2) {
        if (x == 1) return 1;
        if (x == 2) return 2;
        return 3;
    } else if (x == 3) {
        if (x != 3) return 4;
        return 5;
    }
    return 6;
}
int main(void) { return f(2); }
