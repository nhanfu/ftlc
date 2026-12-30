long buf[4];
void f(long *p, long c) {
    long x = *p;
    if (c) {
        p[1] = 2;
    }
    *p = x;
}
int main(int argc, char **argv) {
    f(buf, argc);
    return 0;
}
