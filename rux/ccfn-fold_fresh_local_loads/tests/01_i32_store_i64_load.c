long f1(void) {
    int t[2];
    t[0] = 7;
    return *(long *)t;
}
int main(void) { return (int)f1(); }
