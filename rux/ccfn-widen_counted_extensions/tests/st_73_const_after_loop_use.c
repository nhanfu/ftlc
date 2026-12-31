long a[64];
long g(void) {
    long s = 0;
    int i;
    for (i = 0; i < 10; i++) s += a[i];
    return s + i;
}
int main(void) { return (int)g(); }
