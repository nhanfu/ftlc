int mz(int a) {
    char b[8];
    b[0] = 1;
    b[0] = 2;
    __builtin_memset(b, 0, 8);
    return b[1] + a;
}
int main(void) { return mz(3); }
