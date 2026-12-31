unsigned int f(unsigned int x) {
    return (x < 1u) + (x >= 1u) * 2 + (x <= 0u) * 4;
}
int main(void) { return f(0) & 255; }
