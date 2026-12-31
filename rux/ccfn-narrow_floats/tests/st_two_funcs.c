static float tab[8];
double plain(double a, double b) { return a * b - 2.5; }
float mixed(float a, double b) { return (float)((double)a * b); }
float only_int(int i) { return (float)(i * 3); }
double plain2(double a) { return a + 1.0; }
float chain(float a) { return a + tab[1]; }
int main(void) { return (int)(plain(1.0, 2.0) + mixed(1.0f, 2.0) + only_int(3) + plain2(0.5) + chain(1.0f)); }
