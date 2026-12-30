int simplify(int x) {
    return (x * 1) + (x & -1) + (x | 0) + (x ^ 0);
}
int main(void) { return simplify(5); }
