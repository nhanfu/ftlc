unsigned f32off(const unsigned char* p, int i) { return p[i+1] | (p[i+2] << 8); }
unsigned char buf[16];
int main(void) { return (int)f32off(buf, 3); }
