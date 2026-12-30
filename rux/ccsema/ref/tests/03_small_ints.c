short sh(char c, unsigned char u) {
    unsigned short w = u;
    long n = c;
    unsigned long m = 7;
    return (short)(w + n + m);
}

int main(void) {
    char c = 1;
    unsigned int k = 2;
    return sh(c, (unsigned char)k);
}
