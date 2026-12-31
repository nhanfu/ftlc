float la(float *a, int n) {
    float s = 0.0f;
    int i;
    for (i = 0; i < n; i++) s = s + a[i] * 0.5f;
    return s;
}
int main(void) { float v[4] = {1, 2, 3, 4}; return (int)la(v, 4); }
