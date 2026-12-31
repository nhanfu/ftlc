void f(long *p, long c) {
    long x = *p;
    if (c > 1) {
    if (c > 2) {
    if (c > 3) {
    if (c > 4) {
    if (c > 5) {
    if (c > 6) {
    if (c > 7) {
    if (c > 8) {
    if (c > 9) {
    if (c > 10) {
    if (c > 11) {
        *p = x;
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
}
int main(int argc, char **argv) {
    long buf[4] = {1, 2, 3, 4};
    f(buf, argc);
    return (int)buf[0];
}
