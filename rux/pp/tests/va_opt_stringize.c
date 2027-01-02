// #__VA_OPT__(...): the string of what the __VA_OPT__ stands for
#define A(...) #__VA_OPT__(x y)
#define B(a,...) #__VA_OPT__(a __VA_ARGS__) z
#define C(p...) #__VA_OPT__(p)
#define D(...) x##__VA_OPT__(y) | __VA_OPT__(y)##z | #__VA_OPT__() | #__VA_OPT__( # __VA_ARGS__ )
A()
A(1)
B(q)
B(q, r,  s)
C()
C(1,2)
D()
D(2)
#define F(a) __VA_OPT__(a) z
#define G __VA_OPT__(a) z
#define H(a) #__VA_OPT__(a) z
F(1)
G
H(2)
