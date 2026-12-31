unsigned f(const unsigned char* p, unsigned* out) { unsigned a = p[0] | ((unsigned)p[1] << 8); *out = p[0]; return a; }
unsigned char buf[16];
unsigned sink;
int main(void) { return (int)f(buf, &sink); }
