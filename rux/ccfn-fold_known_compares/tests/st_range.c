unsigned int f(unsigned int x) {
    return ((x & 7) < 8) + ((x & 3) <= 3) * 2 + ((x & 15) > 99) * 4;
}
int main(void) { return f(9) & 255; }
