volatile int sink;
int f(int a, int b) {
    int r = a % 4;
    if (r == 0) sink = 1;
    if (r != 0) sink = 2;
    return b;
}
int main(void) { return f(8, 1); }
