int f(char c) {
    return -c + ~c;
}

unsigned g(unsigned short s) {
    return -s;
}

int main(void) {
    return f(1) + g(2);
}
