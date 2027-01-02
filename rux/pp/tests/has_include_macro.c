// __has_include written by a macro, with a macro as its operand, and for headers that do not exist
#ifdef __has_include
#  define H __has_include
#else
#  define H(x) 0
#endif
#define H2(x) __has_include(x)
#define NAME <stddef.h>
#if __has_include(<no_such_header_xyz.h>)
bad1
#endif
#if H(<no_such_header_xyz.h>) || H2(<no/such.h>) || H("no_such_header_xyz.h")
bad2
#endif
#if __has_include(<stddef.h>) && __has_include(<stdarg.h>)
yes1
#endif
#if H(<stddef.h>) && H2(<limits.h>)
yes2
#endif
#if __has_include(NAME) && H(NAME)
yes3
#endif
#if 0 && H(<no_such_header_xyz.h>)
bad3
#endif
#if H("has_include_macro.c") && !H2("no_such_header_xyz.h")
yes4
#endif
