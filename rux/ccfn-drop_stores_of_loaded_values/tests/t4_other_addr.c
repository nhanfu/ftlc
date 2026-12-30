long buf[4];
void f(long *p, long *q) {
    long x = *p;
    q[0] = x;
    p[1] = x;
}
int main(int argc, char **argv) {
    f(buf, buf + argc);
    return 0;
}
