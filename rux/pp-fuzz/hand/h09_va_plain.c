#define V(...) __VA_ARGS__
[V()] [V(,)] [V(a,b)] [V( a , b )]
#define W(a,...) #__VA_ARGS__
W(1) W(1,2,3)
