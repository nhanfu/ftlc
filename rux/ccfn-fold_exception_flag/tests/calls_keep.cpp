// calls that keep the flag (no throw) between the flag accesses, and calls that may throw
int pure(int x) { return x * 3 + 1; }
int mayth(int x) { if (x == 9) throw x; return x; }
int keep_run(int a) {
    int r = 0;
    try {
        r = pure(a);
        r += pure(r);
        r += mayth(a);
    } catch (int e) { r = e + pure(e); }
    return r;
}
int main() { return keep_run(4) + keep_run(9); }
