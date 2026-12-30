int sum(const int *v, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s = s + v[i];
    return s;
}
long diff_scaled(long a, int b) { return (a - b) * 3; }
int main(void) { int v[3] = {1, 2, 3}; return (sum(v, 3) + (int)diff_scaled(9, 2)) & 127; }
