int dw(char *p, int n) {
    int i = 0;
    int c = 0;
    do {
        c += p[i];
        i += 1;
    } while (i + 3 != n);
    return c;
}
int main(void) { char p[32]; for (int i = 0; i < 32; i++) p[i] = (char)i; return dw(p, 20); }
