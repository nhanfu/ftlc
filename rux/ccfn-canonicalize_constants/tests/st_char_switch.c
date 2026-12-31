int f(unsigned char c, int y) {
    switch (c) {
    case 200: return y + 200;
    case 201: return y - 200;
    case 7: return y * 200;
    default: break;
    }
    return y + 200 + 7;
}
int main(void) { return f(200, 1); }
