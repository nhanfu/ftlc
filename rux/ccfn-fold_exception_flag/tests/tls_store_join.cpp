// a store to a lazy thread_local on one arm: the guard check at the join is decided by the arms
int init_val();
thread_local int tw = init_val();
int setif(int c) {
    if (c) tw = 5;
    return tw;
}
int setif2(int c, int d) {
    if (c) { tw = d; }
    if (d) { tw = 2; }
    return tw + 1;
}
int main() { return setif(1) + setif(0) + setif2(1, 0) + setif2(0, 3); }
