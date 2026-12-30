#define foo foo
foo
#define f(x) g(x)
#define g(x) f(x)
f(1) g(2)
#define A B
#define B A
A B
