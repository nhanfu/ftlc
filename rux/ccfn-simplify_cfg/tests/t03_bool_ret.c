int h(int a, int b) {
    if (a < b) return 1;
    return 0;
}
int main(void) { return h(1, 2) + h(3, 2); }
