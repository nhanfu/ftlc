// nested handlers and rethrow: many blocks test the flag after a call
int inner(int x) { if (x & 1) throw x; return x; }
int middle(int x) {
    try { return inner(x) + inner(x + 2); }
    catch (int e) { if (e > 3) throw e + 1; return -e; }
}
int outer(int x) {
    int r = 0;
    try { r = middle(x); } catch (int e) { r = e * 3; }
    try { r += middle(x + 1); } catch (int e) { r -= e; }
    return r;
}
int main() { return outer(2) + outer(5); }
