// dead code behind a constant condition is not emitted, at -O0 too: its calls of
// an undefined function must not reach the linker
#include <stdio.h>

void link_error(void);

static void dead(void) { link_error(); }

static int pick(int a) {
    // Phi operands of the removed edges go with them
    return (1 == 2) ? (link_error(), a) : a ? a + (0 && (link_error(), 1)) : (1 || (link_error(), 1));
}

int main(int argc, char **argv) {
    if (0) link_error();
    if (sizeof(int) != 4) link_error();
    if (!1) dead();
    if (argc > 100 && 0) link_error();
    if (0 && argc) link_error();
    if ((printf("x\n"), 1) == 2) link_error();
    if (({ 1; }) == 2) link_error();
    if (({ int q = argc; q = q; (unsigned char)300; }) > 100) link_error();
    if ((argc, -1LL) == 5000000000LL) link_error();
    if ((argc, -1) > 0) link_error();
    if ((argc, 0xffffffffu) < 5u) link_error();

    switch (sizeof(long)) { case 8: printf("eight\n"); break; case 4: link_error(); break; default: link_error(); }
    switch ((argc, 7)) { case 1 ... 9: printf("range\n"); break; case -5 ... -1: printf("bad\n"); break; default: printf("bad\n"); }
    switch ((argc, -3)) { case 1: link_error(); break; case -5 ... -1: printf("negative\n"); break; default: link_error(); }
    switch ((argc, -3LL)) { case -3: printf("wide\n"); break; case 3: link_error(); break; default: link_error(); }
    switch ((argc, 42)) { case 1: link_error(); break; case 2: link_error(); }

    // a label in dead code that live code jumps to stays
    static int once;
    if (0) { again: printf("in\n"); return 3; }
    printf("%d %d\n", pick(argc), pick(argc - 1));
    if (!once++) goto again;
    return 0;
}
