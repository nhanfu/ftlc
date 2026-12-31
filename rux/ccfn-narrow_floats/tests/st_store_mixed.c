void sm(float *p, double d, int n) {
    *p = (float)(d * 2.0);
    p[1] = (float)(d + (double)n);
    p[2] = (float)d;
}
int main(void) { float a[3]; sm(a, 1.5, 2); return (int)a[0]; }
