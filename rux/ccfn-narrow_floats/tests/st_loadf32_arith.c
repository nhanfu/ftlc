static float gp[4];
double lf(float *p) { return (double)p[0] + (double)p[1]; }
float lg(void) { return gp[0] * gp[1] + gp[2]; }
int main(void) { return (int)lf(gp) + (int)lg(); }
