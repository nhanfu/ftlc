float s1(int i) { return (float)i; }
float s2(long l) { return (float)(double)l; }
double s3(long l) { double d = (double)l; return d * 2.0; }
int main(void) { return (int)s1(3) + (int)s2(5L) + (int)s3(7L); }
