long lb[4];
int ib[4];
void f(long *p, int *q) {
    long x = *p;
    *q = (int)x;
    *p = *q;
    int y = *q;
    *q = y;
}
int main(int argc, char **argv) {
    f(lb, ib);
    return ib[0];
}
