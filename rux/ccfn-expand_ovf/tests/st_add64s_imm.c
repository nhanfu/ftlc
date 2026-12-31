long addimm(long a) {
    long r;
    if (__builtin_add_overflow(a, 5L, &r)) return -1;
    return r;
}
long subimm(long a) {
    long r;
    if (__builtin_sub_overflow(7L, a, &r)) return -1;
    return r;
}
int main(void) { return (int)((addimm(3) + subimm(2)) & 127); }
