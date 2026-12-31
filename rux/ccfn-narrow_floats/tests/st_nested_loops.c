float nl(float *a, int n, int m) {
    float s = 0.0f;
    int i, j;
    for (i = 0; i < n; i++) {
        double t = (double)a[i];
        for (j = 0; j < m; j++) {
            double u = t * (double)j;
            s = s + (float)u;
        }
    }
    return s;
}
int main(void) { float v[3] = {1.0f, 2.0f, 3.0f}; return (int)nl(v, 3, 4); }
