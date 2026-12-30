long cp(char *d, char *s, long n) {
    long i = 0;
    do {
        d[i] = s[i] + 1;
        i += 1;
    } while (i + 5 < n);
    return i;
}
int main(void) { char d[32], s[32]; for (int i = 0; i < 32; i++) s[i] = (char)i; return (int)cp(d, s, 20); }
