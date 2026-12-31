unsigned f(void) { unsigned char* p = (unsigned char*)4096; return p[0] | ((unsigned)p[1] << 8); }
int main(void) { return (int)f(); }
