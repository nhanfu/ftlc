int tail_sum(int n) {
    int s = 0;
    if (n > 1) {
        for (int i = 1; i < n; i++) {
            if (i >= 1) s += i * 3;
            if (i > 0) s ^= i;
        }
    }
    return s;
}
int main(int argc, char **argv) { return tail_sum(argc + 5); }
