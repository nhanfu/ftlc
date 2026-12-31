// try inside a loop: the flag at the loop header is a join of the entry and the back edge
int step(int x) { if (x == 7) throw x; return x + 1; }
int loop_join(int n) {
    int s = 0;
    for (int i = 0; i < n; ++i) {
        try { s += step(i); } catch (int e) { s -= e; }
    }
    return s;
}
int main() { return loop_join(12); }
