long a[64];
long g(void) {
    long s = 0;
    for (int i = 0; i < 9; i++) s += a[i + 1];
    return s;
}
int main(void) { return (int)g(); }
