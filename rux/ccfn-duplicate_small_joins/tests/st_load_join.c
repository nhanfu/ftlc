int tab[8];
int ld(int c, int i) {
    int x;
    if (c) x = tab[i]; else x = tab[i + 1];
    return x;
}
int main(void) { tab[1] = 3; return ld(1, 0); }
