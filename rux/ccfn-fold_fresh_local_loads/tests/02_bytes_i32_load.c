int f2(void) {
    unsigned char b[8];
    b[0] = 1;
    b[1] = 2;
    return *(int *)b;
}
int main(void) { return f2(); }
