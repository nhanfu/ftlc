int lt(int a, int b) {
    if (a < b) return 0;
    return 1;
}
long wide(long a, long b) {
    if (a == b) return 0;
    return 1;
}
int main(void) { return lt(1, 2) + (int)wide(3, 3); }
