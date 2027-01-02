struct v { int a, b, c, d, e, f, g, h; };
static int sum(int x, int y) {
    struct v p = { x, y, x + 1, y + 1, x + 2, y + 2, x + 3, y + 3 };
    struct v q = p;
    q.a += q.b; q.c += q.d; q.e += q.f; q.g += q.h;
    struct v r = q;
    r.a += r.c; r.e += r.g; r.b *= r.d; r.f *= r.h;
    struct v t = r;
    t.a ^= t.b; t.e ^= t.f;
    return t.a + t.e * 3 + t.c - t.g;
}
int main(int argc, char **argv) {
    int s = 0;
    for (int i = 0; i < 1000; i++) s += sum(i, argc) + sum(argc, i);
    return s & 127;
}
