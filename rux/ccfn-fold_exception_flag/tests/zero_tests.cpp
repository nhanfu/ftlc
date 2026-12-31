// a compare of the flag after a store: branches on the flag value that the handlers set
int g1(int x) { if (x < 0) throw x; return x; }
int zt(int a, int b) {
    int r = 0;
    try { r = g1(a); } catch (int e) { r = e; }
    if (r == 0) r = b;
    try { r += g1(b); } catch (int e) { r ^= e; }
    if (r != 3) r = r * 2;
    return r;
}
int main() { return zt(-2, 5) + zt(4, -1); }
