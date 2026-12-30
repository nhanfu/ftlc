float e1(float x) { double d = (double)x + 1.4012984643248171e-45; return (float)d; }
float e2(float x) { double d = (double)x * 3.4028234663852886e+38; return (float)d; }
float e3(float x) { double d = (double)x + 16777217.0; return (float)d; }
float e4(float x) { double d = (double)x * 0.1; return (float)d; }
float e5(float x) { double d = (double)x * 2.0 - 0.5; return (float)d; }
float e6(float x) { double d = (double)x * 9.3132257461547852e-10; return (float)(d - 1.0); }
float e7(float x) { double d = (double)x * -0.0; return (float)(d + 4.0); }
int main(void) { return (int)(e1(1.0f) + e2(1.0f) + e3(1.0f) + e4(1.0f) + e5(1.0f) + e6(1.0f) + e7(1.0f)); }
