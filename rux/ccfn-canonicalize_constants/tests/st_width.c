long g(long x) {
    int b = (int)x + 7;
    long a = x + 7L;
    unsigned char c = 7;
    short s = 7;
    return a + b + c + s + 7L;
}
int main(void) { return (int)g(2); }
