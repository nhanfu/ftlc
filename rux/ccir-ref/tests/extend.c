int extend(int x) {
    return (unsigned char)(x & 255);
}
int main(void) { return extend(300); }
