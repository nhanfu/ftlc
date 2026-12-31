static int z[10];
static unsigned char pad[6];
int f(void) { return z[3] + pad[5] + z[9]; }
int main(void) { return f(); }
