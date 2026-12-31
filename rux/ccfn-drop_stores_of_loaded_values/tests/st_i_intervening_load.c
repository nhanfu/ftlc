void f(long *p, long *q) {
    long x = *p;
    long y = *q;
    *p = x;
    q[1] = y;
}
int main(int argc, char **argv) {
    long buf[4] = {1, 2, 3, 4};
    f(buf, buf + 2);
    return (int)buf[0];
}
