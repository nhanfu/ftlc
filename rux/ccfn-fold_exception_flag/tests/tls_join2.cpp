// two accesses to a lazy thread_local on both arms of a branch, then a third access at the join
int init_val();
thread_local int tw = init_val();
int arm(int c) {
    int r = 0;
    if (c) { r = tw; r += tw; } else { r = tw * 2; }
    return r + tw;
}
int main() { return arm(1) + arm(0); }
