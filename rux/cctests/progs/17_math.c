#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.6f %.6f\n", sqrt(2.0), cbrt(27.0));
    printf("%.4f %.4f %.4f\n", pow(2.0, 0.5), exp(1.0), log(10.0));
    printf("%g %g %g %g\n", floor(-2.5), ceil(-2.5), round(2.5), trunc(-2.7));
    printf("%g %g\n", fabs(-3.25), fmod(10.0, 3.0));
    printf("%.5f %.5f\n", sin(0.5), cos(0.5));
    printf("%d %d\n", isnan(sqrt(-1.0)) != 0, isinf(1.0 / 0.0) != 0);
    printf("%g %g\n", fmax(1.5, -2.0), hypot(3.0, 4.0));
    return 0;
}
