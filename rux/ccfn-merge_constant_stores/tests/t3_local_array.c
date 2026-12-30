int g(void) {
    unsigned char b[8];
    b[0] = 0x11; b[1] = 0x22; b[2] = 0x33; b[3] = 0x44;
    b[4] = 0; b[5] = 0; b[6] = 0; b[7] = 0;
    return b[2] + b[5];
}
int main(void) { return g(); }
