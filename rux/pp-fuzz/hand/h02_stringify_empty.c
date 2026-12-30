#define S(x) #x
S()
S( )
S(/* c */)
#define T(x,y) [#x|#y]
T(,)
T( , )
