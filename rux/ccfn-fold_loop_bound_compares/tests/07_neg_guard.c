int down(int n) {
    int s = 0;
    if (n >= 4) {
        for (int i = 4; i < n; i++) {
            if (i >= 3) s += i;
            if (i < 4) s -= 9;
        }
    }
    return s;
}
int main(int argc, char **argv) { return down(argc + 3); }
