long a[64];
long g(void) {
    for (int i = 0; i < 10; i++) a[i] = i;
    return a[9];
}
int main(void) { return (int)g(); }
