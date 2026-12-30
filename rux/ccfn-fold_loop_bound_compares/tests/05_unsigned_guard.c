int count_below(int n, int m) {
    int c = 0;
    if (m > 2) {
        for (int i = 2; i < m; i++) {
            if (i > 1) c += n;
            if (i <= m) c -= 1;
        }
    }
    return c + n;
}
int main(int argc, char **argv) { return count_below(argc, argc + 9); }
