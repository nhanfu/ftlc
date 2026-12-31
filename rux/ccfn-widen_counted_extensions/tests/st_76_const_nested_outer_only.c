long a[64];
long g(void) {
    long s = 0;
    for (int i = 0; i < 10; i++) {
        s += a[i];
        for (int j = 0; j < 3; j++) s += j;
    }
    return s;
}
int main(void) { return (int)g(); }
