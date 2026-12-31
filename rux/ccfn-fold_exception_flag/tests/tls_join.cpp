// lazy guard read on both arms of a branch, joined afterwards
int init_val();
thread_local int tw = init_val();
int pick(int c) {
    int r = 0;
    if (c) r = tw; else r = tw + 2;
    return r + tw;
}
int main() { return pick(1) + pick(0); }
