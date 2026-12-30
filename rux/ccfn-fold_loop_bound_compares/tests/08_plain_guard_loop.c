int plain(int n, int *p) {
    int s = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (p[i] > 0) s += p[i];
            if (i < n) s++;
        }
    }
    return s;
}
int main(int argc, char **argv) { int a[8] = {1,2,3,4,5,6,7,8}; return plain(argc + 4, a); }
