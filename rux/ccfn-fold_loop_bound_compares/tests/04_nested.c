int tri(int n) {
    int t = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                t += j;
                if (j >= 0) t ^= 5;
            }
            if (i >= 0) t += 1;
        }
    }
    return t;
}
int main(int argc, char **argv) { return tri(argc + 7); }
