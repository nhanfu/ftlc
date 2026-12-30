float lp(float x, int n) {
    double last = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        last = (double)x * 0.25 + (double)i;
    }
    return (float)(last * 3.0);
}
int main(void) { return (int)lp(2.0f, 4); }
