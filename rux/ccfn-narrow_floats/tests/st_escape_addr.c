void sink(float *p);
float e1(float x) {
    float t;
    double d = (double)x * 2.0;
    t = (float)d;
    sink(&t);
    return t;
}
int main(void) { return (int)e1(1.0f); }
