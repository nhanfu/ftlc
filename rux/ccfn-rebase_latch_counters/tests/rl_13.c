int isum(int *p, int n) {
    int s = 0;
    int i = 0;
    do {
        s += p[i];
        i += 1;
    } while (i + 2 < n);
    return s;
}
int main(void) { int p[32]; for (int i = 0; i < 32; i++) p[i] = i; return isum(p, 20); }
