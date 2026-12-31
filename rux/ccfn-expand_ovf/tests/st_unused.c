int unused_add(int a, int b) {
    int r;
    (void)__builtin_add_overflow(a, b, &r);
    return a - b;
}
int main(void) { return unused_add(3, 4) & 127; }
