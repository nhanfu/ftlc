int f(int *p, int n) {
    int *q = p, *r = p;
    while (n) {
        q = p + 1;
        r = p + 1;
        n--;
    }
    return *q + *r;
}
int g[4];
int main(void) { return f(g, 3); }
