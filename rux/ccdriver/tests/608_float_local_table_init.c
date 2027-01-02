#include <stdio.h>

/* local tables whose float and double slots are initialised with integer values: they must be stored
   as floating values. Keep fractional constants out of this file: one of them makes
   constant_local_tables refuse the whole unit and hides the case. */
struct S { float x; double y; int z; };

int main(void) {
    float m[4] = {4, 9, 16, 25};
    double d[4] = {4, 9, -16, 25};
    struct S s[2] = {{1, 2, 3}, {4, 5, 6}};
    int k[4] = {4, 9, 16, 25};
    float big[4] = {1e10, 2, 3, 4};
    for (int i = 0; i < 4; i++) printf("%g %g %d\n", m[i], d[i], k[i]);
    for (int i = 0; i < 2; i++) printf("%g %g %d\n", s[i].x, s[i].y, s[i].z);
    for (int i = 0; i < 4; i++) printf("%g\n", big[i]);
    return 0;
}
