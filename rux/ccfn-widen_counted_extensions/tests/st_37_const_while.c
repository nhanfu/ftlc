long a[64];
long g(void) {
    long s = 0;
    int i = 0;
    while (i < 10) {
        s += a[i];
        i++;
    }
    return s;
}
int main(void) { return (int)g(); }
