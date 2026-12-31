long a[64];
long g(void) {
    for (int i = 0; i < 10; i++) a[i] = (long)i - 5;
    return a[0];
}
int main(void) { return (int)g(); }
