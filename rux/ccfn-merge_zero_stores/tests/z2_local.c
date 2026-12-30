int z2(void) {
    long buf[4];
    buf[0] = 0; buf[1] = 0; buf[2] = 0; buf[3] = 0;
    return (int)(buf[0] + buf[2]);
}
int main(void) { return z2(); }
