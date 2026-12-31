long buf[4];
void f(long *p) {
    long x = *p;
    *p = x;
    *p = x;
}
int main(int argc, char **argv) {
    f(buf);
    return (int)buf[0];
}
