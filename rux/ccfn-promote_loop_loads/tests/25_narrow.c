int f(unsigned char *c, short *s, long n) {
    long i = 0;
    do {
        c[0] = c[0] + i;
        s[0] = s[0] + c[0];
        i++;
    } while (i < n);
    return s[0];
}
int main(void) { unsigned char c[1] = {1}; short s[1] = {2}; return f(c, s, 9) & 255; }
