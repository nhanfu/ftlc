double d = 2.0 * 3.5 + 1.0;
float f = 1.5f / 0.5f;
double g = (2.0 * 3.5 + 1.0) * 2.0 - 1.5f / 0.5f;
int cmp = (1.5 < 2.0) + (2.0 <= 1.0);
double neg = -(1.0 + 2.0) * 3.0;
double sd(void) { static double t = 1.5 * 2.0; static float u = 4.0f / 8.0f; return t + u; }
int main(void) { return (int)(d + f + g + neg + sd()) + cmp; }
