void f(long *p, long c) {
    long x = *p;
    switch (c) {
        case 1:
            *p = x;
            break;
        case 2:
            p[1] = 5;
            break;
        default:
            *p = x;
            break;
    }
}
int main(int argc, char **argv) {
    long buf[4] = {1, 2, 3, 4};
    f(buf, argc);
    return (int)buf[0];
}
