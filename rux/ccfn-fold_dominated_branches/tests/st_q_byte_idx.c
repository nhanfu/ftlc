int f(unsigned char *s, int n) {
    int i;
    int r = 0;
    for (i = 0; i < n; i++) {
        if (i < 3) {
            if (s[i] != 0) {
                if (i < 4) r += s[i];
            }
        }
    }
    return r;
}
int main(void) { unsigned char b[6] = {1,2,3,4,5,6}; return f(b, 6); }
