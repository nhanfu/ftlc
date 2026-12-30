int sum_guarded(int n) {
    int s = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (i >= 0) s += i;
            if (i < n) s += 2;
        }
    }
    return s;
}
int main(int argc, char **argv) { return sum_guarded(argc * 10); }
