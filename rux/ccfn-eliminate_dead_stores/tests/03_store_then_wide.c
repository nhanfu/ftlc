long h(int a) {
    long y = 0;
    int z[2];
    z[0] = a;
    z[0] = a + 2;
    z[1] = a - 1;
    return z[0] + (long)z[1] + y;
}
int main(void) { return (int)h(4); }
