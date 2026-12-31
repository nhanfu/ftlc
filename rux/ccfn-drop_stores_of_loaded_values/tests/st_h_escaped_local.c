extern void h(long *);
long f(long c) {
    long a = c;
    long x = a;
    a = x;
    h(&a);
    long y = a;
    a = y;
    h(&a);
    return a;
}
int main(int argc, char **argv) {
    return (int)f(argc);
}
void h(long *p) { *p = *p + 1; }
