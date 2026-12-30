int fact(int n);
void touch(int *p);
int printf_like(const char *fmt, ...);

int fact(int n) {
    if (n <= 1)
        return 1;
    return n * fact(n - 1);
}

void touch(int *p) {
    *p = fact(3);
}

int main(void) {
    int v = 0;
    touch(&v);
    return v;
}
