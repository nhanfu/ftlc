float pn(int c, float x) {
    double d;
    if (c) d = (double)x; else d = 0.1;
    return (float)(d * 3.0);
}
int main(void) { return (int)pn(0, 3.0f); }
