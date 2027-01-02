static float a[2048];
void f(float v) { for (int i = 0; i < 2000; i++) a[i] = v; }
int main(void) { f(2.5f); return (int)(a[0] + a[1999] + a[2000]); }
