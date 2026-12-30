int sw(int a) {
    switch (a) {
        case 1: return 10;
        case 2: return 20;
        case 3: return 10;
        default: return 0;
    }
}
int main(void) { return sw(2) + sw(7); }
