// a chain of handlers, each one a join of two throw sites
int t1(int x) { if (x == 1) throw 1; return x; }
int t2(int x) { if (x == 2) throw 2; return x; }
int t3(int x) { if (x == 3) throw 3; return x; }
int chain(int x) {
    int r = 0;
    try {
        if (x > 0) r = t1(x); else r = t2(x);
        r += t3(x);
    } catch (int e) {
        if (e == 1) r = 10;
        else if (e == 2) r = 20;
        else r = 30;
    }
    return r + x;
}
int main() { return chain(1) + chain(2) + chain(3) + chain(-4); }
