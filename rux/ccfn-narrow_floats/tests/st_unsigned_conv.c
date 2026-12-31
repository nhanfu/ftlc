float uc1(unsigned x) { return (float)x; }
float uc2(unsigned long x) { return (float)(double)x; }
unsigned char uc3(float x) { double d = (double)x * 2.0; return (unsigned char)d; }
int main(void) { return (int)uc1(3u) + (int)uc2(9UL) + uc3(1.5f); }
