long a[64];
long g(void) {
    long s = 0;
    for (int i = 12; i < 10; i++) s += a[i];
    return s;
}
int main(void) { return (int)g(); }
