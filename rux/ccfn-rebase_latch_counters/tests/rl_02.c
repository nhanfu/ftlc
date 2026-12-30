int walk(char *a, int n) {
    int s = 0;
    int i = 0;
    do {
        a[i] = (char)(s + 1);
        s += a[i];
        i += 1;
    } while (i + 2 < n);
    return s;
}
int main(void) { char a[32]; return walk(a, 20); }
