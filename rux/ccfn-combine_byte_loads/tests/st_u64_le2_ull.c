unsigned long long f(const unsigned char* p) { return (unsigned long long)p[0] | ((unsigned long long)p[1] << 8ull); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
