long buf[4];
void f(long *p, long c) {
    long x = *p;
    if (c) {
        *p = x;
    } else {
        p[1] = 3;
    }
}
int main(int argc, char **argv) {
    f(buf, argc);
    return (int)buf[1];
}
