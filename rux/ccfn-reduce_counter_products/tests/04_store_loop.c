long a[4096];
void f(long n) {
    long i = 0;
    for (;;) {
        if (i >= n) break;
        a[i * 4] = i;
        i = i + 3;
    }
}
int main(void) { f(1000); return (int)a[12]; }
