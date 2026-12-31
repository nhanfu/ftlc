int f(int x) {
    switch (x) {
    case 3:
        if (x != 3) return 1;
        return 2;
    default:
        if (x == 3) return 4;
        return 5;
    }
}
int main(void) { return f(3); }
