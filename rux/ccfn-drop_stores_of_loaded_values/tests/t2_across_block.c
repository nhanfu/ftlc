long buf[4];
long g(long *p, long c) {
    long x = *p;
    if (c > 0) {
        c = c + 1;
    }
    *p = x;
    return c;
}
int main(int argc, char **argv) {
    return (int)g(buf, argc);
}
