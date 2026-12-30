short f7(void) {
    signed char b[4];
    b[1] = -128;
    return *(short *)b;
}
int main(void) { return f7() & 255; }
