long buf[4];
long f(long *p, long c) {
    long x = *p;
    long y = c * 3;
    *p = x;
    return y;
}
int main(int argc, char **argv) {
    return (int)f(buf, argc);
}
