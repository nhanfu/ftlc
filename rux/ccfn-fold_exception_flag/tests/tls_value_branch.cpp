// a branch on a lazy thread_local's value: the arm reads it again under the nonzero flag state
int init_val();
thread_local int tw = init_val();
int vb(int c) {
    if (tw) return tw + c;
    return c;
}
int vb2(int c) {
    int r = 0;
    if (tw > c) r = tw - c; else r = tw;
    return r + tw;
}
int main() { return vb(2) + vb2(3); }
