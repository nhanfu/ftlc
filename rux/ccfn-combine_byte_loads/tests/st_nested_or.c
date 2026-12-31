unsigned f(const unsigned char* p) { return (p[0] | ((unsigned)p[1] << 8)) | ((unsigned)(p[2] | ((unsigned)p[3] << 8)) << 16); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
