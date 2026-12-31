int lc(float *a, int n) {
    int i, c = 0;
    double lim = 2.0;
    for (i = 0; i < n; i++) {
        double v = (double)a[i];
        if (v != v) c++;
        else if (v < lim) c += 2;
        else if (v >= -lim) c += 3;
    }
    return c;
}
int main(void) { float v[2] = {1.0f, 3.0f}; return lc(v, 2); }
