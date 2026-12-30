#include <stdio.h>
#include <math.h>
#include <float.h>
int main(void) {
    printf("%d %d\n", DBL_DIG, FLT_DIG);
    printf("%g %g\n", DBL_MAX, DBL_MIN);
    printf("%d\n", (int)(FLT_EPSILON * 1e8f));
    double inf = INFINITY, nan_ = NAN;
    printf("%d %d %d\n", isinf(inf) != 0, isnan(nan_) != 0, nan_ == nan_);
    printf("%g %g\n", -inf, inf - inf == 0 ? 1.0 : 0.0);
    return 0;
}
