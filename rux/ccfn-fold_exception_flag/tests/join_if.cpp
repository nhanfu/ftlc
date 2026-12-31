// try/catch on both arms of an if: the flag at the join is decided by the arms
int risky(int x) { if (x > 5) throw x; return x * 2; }
int join_if(int a, int b) {
    int r = 0;
    if (a > 0) {
        try { r = risky(a); } catch (int e) { r = -e; }
    } else {
        r = b;
    }
    try { r += risky(b); } catch (int e) { r = e; }
    return r;
}
int main() { return join_if(3, 4) + join_if(-1, 9); }
