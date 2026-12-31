float sw(int k, float x) {
    double d = (double)x;
    switch (k) {
        case 0: d = d * 2.0; break;
        case 1: d = d + 0.5; break;
        case 2: d = (double)(float)(d * d); break;
        case 3: return (float)d;
        default: d = 1.0;
    }
    return (float)d;
}
int main(void) { return (int)sw(2, 3.0f); }
