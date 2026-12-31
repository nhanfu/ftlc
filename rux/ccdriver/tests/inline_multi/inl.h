#ifndef INL_H
#define INL_H
static inline int sadd(int a, int b) { return a + b; }
static inline int spow(int a, int n) { int r = 1; while (n-- > 0) r *= a; return r; }
static inline int tucount(void) { static int n = 5; return ++n; }
inline int madd(int a, int b) { return a * 3 + b; }
inline int shared_counter(void) { static int n = 20; return ++n; }
extern int other(int);
extern int use_static_counter(void);
#endif
