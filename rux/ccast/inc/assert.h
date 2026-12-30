#ifndef _ASSERT_H
#define _ASSERT_H 1
#ifdef NDEBUG
#define assert(expr) ((void)0)
#else
extern void __assert_fail(const char *, const char *, unsigned int, const char *);
#define assert(expr) ((expr) ? (void)0 : __assert_fail(#expr, __FILE__, __LINE__, ""))
#endif
#endif
