#define f(a) a*g
#define g(a) f(a)
f(2)(9)
#define h(x) x f
h(1)(2)
