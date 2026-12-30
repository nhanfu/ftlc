int lookup(int *tbl, int k, int n) {
    int s = 0;
    for (int i = 0; i < n; i++)
        s += tbl[k] * i;
    return s;
}
int main(void) { int t[4] = {0}; return lookup(t, 1, 3); }
