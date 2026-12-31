long f(int x) {
    int a = (int)0x80000000;
    long b = 0x80000000L;
    unsigned int u = 0x80000000u;
    char c = -1;
    unsigned char d = 255;
    short e = -1;
    return a + b + u + c + d + e + x + (long)(int)0x80000000 + 0x80000000L;
}
int main(void) { return (int)f(0); }
