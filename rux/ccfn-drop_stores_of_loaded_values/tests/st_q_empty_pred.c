long g2;
void f(long *p, long c) {
    long x = *p;
    if (c > 5) {
        g2 = 1;
        return;
    }
    *p = x;
}
int main(int argc, char **argv) {
    long buf[4] = {1, 2, 3, 4};
    f(buf, argc);
    return (int)buf[0];
}
