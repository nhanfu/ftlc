float pj(int c, float x) {
    double d = c ? (double)x : 1.0;
    double e = c > 2 ? d : (double)x * 2.0;
    return (float)e;
}
int main(void) { return (int)pj(1, 3.0f); }
