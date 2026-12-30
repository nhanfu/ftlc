#include <stdio.h>
int main(void) {
    double d = 3.14159265358979;
    float f = 2.5f;
    printf("%f %.2f %10.3f|%-10.1f|\n", d, d, d, d);
    printf("%e %.3E %g %G\n", d, d * 1000, d, 1e-7);
    printf("%g %g %g\n", 100000.0, 1000000.0, 0.0001);
    printf("%f %e\n", (double)f, (double)f * 4);
    printf("%.0f %.0f %.0f\n", 0.5, 1.5, 2.5);
    printf("%5.1f%%\n", 99.44);
    return 0;
}
