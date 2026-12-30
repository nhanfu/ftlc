float gbuf[8];
double sinkv(double v);
float lx(float x, int n) {
    int i = 0;
    double t;
    for (;;) {
        t = (double)(float)((double)gbuf[i & 7] * 0.5);
        i = i + 1;
        if (i >= n) {
            break;
        }
    }
    return (float)(sinkv(t) + (double)x);
}
int main(void) { return (int)lx(1.0f, 3); }
