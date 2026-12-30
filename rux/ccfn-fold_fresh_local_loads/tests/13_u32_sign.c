unsigned f13(void) {
    unsigned char b[8];
    b[3] = 255;
    return *(unsigned *)b;
}
int main(void) { return (int)(f13() & 127); }
