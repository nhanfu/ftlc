int f(int a) { double d = a * 0.5; float g = (float)d; return (int)(d + d) + (int)g; }
int main(void) { return f(7); }
