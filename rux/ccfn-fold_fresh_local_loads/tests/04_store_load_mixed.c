int f4(int a) {
    unsigned char b[16];
    b[2] = 9;
    int r = *(int *)(b + 2);
    return r + a;
}
int main(void) { return f4(1); }
