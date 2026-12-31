#include <math.h>
extern void ext(void);
float f(float x) { float a = sinf(x); ext(); return a + cosf(x); }
int main(void) { return (int)f(0.5f); }
