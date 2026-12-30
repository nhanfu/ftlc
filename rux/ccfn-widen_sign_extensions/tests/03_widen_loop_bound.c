void fill(char *p, int n) {
    for (int i = 0; i < n; i++)
        p[i] = (char)i;
}
int main(void) { char p[8]; fill(p, 8); return p[3]; }
