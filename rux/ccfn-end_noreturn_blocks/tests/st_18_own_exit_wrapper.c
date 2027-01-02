/* A program's own `exit` shares its name with the runtime's: the call inside it still never returns. */
int exit(int c) {
    __builtin_exit(c);
    return 0;
}
int main(void) { return exit(17); }
