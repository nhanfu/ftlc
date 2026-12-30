long a[4096];
long f(unsigned int n) {
    long s = 0;
    long i = 0;
    for (;;) {
        s += a[i * 8];
        i++;
        if ((unsigned long)i < (unsigned long)n) continue;
        break;
    }
    return s;
}
int main(void) { return (int)f(100); }
