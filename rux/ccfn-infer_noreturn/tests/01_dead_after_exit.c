// -O1 and -O2 only: link_error has no body, so the build links only when the code after each call is gone.
#include <stdio.h>
#include <stdlib.h>

void link_error(void);

static void by_exit(int x) { exit(x); }
static void by_chain(int x) { if (x > 7) by_exit(1); by_exit(2); }
static void by_loop(void) { for (;;) { } }
static void by_abort(void) { abort(); }
static _Noreturn void by_attr(void) { exit(3); }

int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5) { exit(1); link_error(); }
    if (argc > 6) { by_exit(1); link_error(); }
    if (argc > 7) { by_chain(argc); link_error(); }
    if (argc > 8) { by_loop(); link_error(); }
    if (argc > 9) { by_abort(); link_error(); }
    if (argc > 10) { by_attr(); link_error(); }
    puts("ok");
    return 0;
}
