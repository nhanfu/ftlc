int f(int x) {
    switch (x) {
    case 7: return x == 7;
    case 9: return x != 9;
    default: return 0;
    }
}
int main(void) { return f(7); }
