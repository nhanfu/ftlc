int f(unsigned int n) {
    int s = 0;
    unsigned int i;
    for (i = 0; i < 16; i++)
        if ((i & 15) < 16) s += (int)i;
    return s + (n < n);
}
int main(void) { return f(4) & 255; }
