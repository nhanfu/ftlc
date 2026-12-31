void f(long *a, long n) {
    long i = 1;
    do {
        a[i] = a[i - 1] + 1;
        i++;
    } while (i < n);
}
int main(void) { long a[4] = {0}; f(a, 4); return (int)a[3]; }
