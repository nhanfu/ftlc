void f(long *p, long c) {
    *p = c;
    long x = *p;
    *p = x;
    if (c) {
        *p = x;
    }
}
int main(int argc, char **argv) {
    long buf[4] = {1, 2, 3, 4};
    f(buf, argc);
    return (int)buf[0];
}
