int ovf_loop(int a) {
    int s = 0;
    for (int i = 0; i < 100; i += 3) {
        int r;
        if (__builtin_add_overflow(i, 5, &r)) s += 1;
        else s += r;
    }
    return s + a;
}
int main(void) { return ovf_loop(2) & 255; }
