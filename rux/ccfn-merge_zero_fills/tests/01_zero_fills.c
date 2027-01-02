struct s { long a, b; int c, d; };
int g(int);
void take(void *);
int f(int x, long y) {
    struct s p = { y, x };
    int arr[4] = { 0 };
    arr[1] = x; arr[0] = 3;
    long z = 0; z = x;
    long w = 0; *(int *)&w = x;
    int q = 0; q = g(x);
    struct s r = {0}; r.c = x + 1; r.a = y / x;
    take(&p); take(arr); take(&z); take(&w); take(&r);
    return q;
}
int main(void) { return f(1, 2); }
