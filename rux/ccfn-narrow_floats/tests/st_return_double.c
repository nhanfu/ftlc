double rd(float x) { return (double)x * 2.0; }
double rd2(float x, double y) { return y > (double)x ? (double)x : y; }
int main(void) { return (int)rd(1.0f) + (int)rd2(1.0f, 2.0); }
