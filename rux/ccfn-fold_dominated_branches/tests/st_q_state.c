int run(int s, int c) {
    int out = 0;
    if (s == 0) {
        if (c == 1) s = 1;
        else if (c == 2) s = 2;
    }
    if (s == 1) {
        if (s == 1) out += 1;
        if (c == 1) { if (s != 1) out += 9; s = 2; }
    }
    if (s == 2) {
        if (s < 3) out += 2;
        if (s > 1 && s < 3) out += 4;
        if (s != 2) out += 8;
    }
    return out;
}
int main(void) { return run(0, 1); }
