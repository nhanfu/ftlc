int t8(int a) {
    int z[2];
    z[0] = a;
    if (a > 3) {
        z[0] = 7;
    }
    z[0] = a + 1;
    return z[1];
}
int main(void) { return t8(5); }
