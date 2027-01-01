/* <complex.h> for the port: the types and the functions are in rt/complex.h, which the driver adds to a unit that
   uses _Complex. */
#ifndef _FTL_COMPLEX_H
#define _FTL_COMPLEX_H
#define complex _Complex
#define _Complex_I (__ftl_cf_mk2(0.0f, 1.0f))
#define I _Complex_I
#define CMPLX(x, y) __ftl_cd_mk2((x), (y))
#define CMPLXF(x, y) __ftl_cf_mk2((x), (y))
#define conj(z) __ftl_cd_conj(z)
#define creal __ftl_creal
#define cimag __ftl_cimag
#define cabs __ftl_cabs
#define carg __ftl_carg
#define cexp __ftl_cexp
#define clog __ftl_clog
#define csqrt __ftl_csqrt
#define cpow __ftl_cpow
#define csin __ftl_csin
#define ccos __ftl_ccos
#define ctan __ftl_ctan
#define csinh __ftl_csinh
#define ccosh __ftl_ccosh
#define ctanh __ftl_ctanh
#define crealf __ftl_crealf
#define cimagf __ftl_cimagf
#define cabsf __ftl_cabsf
#define cargf __ftl_cargf
#define conjf __ftl_conjf
#define csqrtf __ftl_csqrtf
#define cexpf __ftl_cexpf
#define clogf __ftl_clogf
#endif
