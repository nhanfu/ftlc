void fill(int *a, long n) {
    if (0 < n) {
        for (long i = 0; i < n; i++) {
            a[i] = (int)i;
            if (i >= 0) a[i] += 1;
            if (i < n) a[i] *= 2;
        }
    }
}
int buf[64];
int main(int argc, char **argv) { fill(buf, argc + 3); return buf[1]; }
