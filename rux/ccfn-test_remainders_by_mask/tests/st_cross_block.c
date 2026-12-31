volatile int sink;
int f(int a, int c) {
    int r = a % 16;
    if (c) { if (r == 0) sink = 1; }
    else { if (r != 0) sink = 2; }
    return 0;
}
int main(void) { return f(8, 1); }
