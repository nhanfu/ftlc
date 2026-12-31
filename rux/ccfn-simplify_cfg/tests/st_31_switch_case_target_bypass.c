int nodef(int x) {
    int r = 5;
    switch (x) {
        case 1: r = 11; break;
        case 2: r = 22;
        case 3: r = 33; break;
    }
    return r + 100;
}
int main(void) { return nodef(0); }
