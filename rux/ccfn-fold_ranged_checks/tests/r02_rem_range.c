unsigned rem_loop(unsigned x) {
    unsigned s = 0;
    for (unsigned i = 0; i < 8; i++) {
        s += (i + x) % 8;
        s += (i & 7) / 8;
    }
    return s;
}
int main(void) { return (int)(rem_loop(5) & 255); }
