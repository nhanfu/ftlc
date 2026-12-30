int switch_test(int x) {
    if (x == 1) return 10;
    if (x == 2) return 20;
    if (x == 3) return 30;
    if (x == 4) return 40;
    if (x == 5) return 50;
    if (x == 6) return 60;
    if (x == 7) return 70;
    if (x == 8) return 80;
    return 0;
}
int main(void) { return switch_test(5); }
