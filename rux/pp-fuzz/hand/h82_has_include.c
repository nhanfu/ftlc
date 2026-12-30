#if __has_include("inc/a.h") && !__has_include(<no_such_h.h>)
A
#endif
#ifdef __has_include
B
#endif
#if defined(__has_include) && __has_include(<inc/a.h>)
C
#endif
