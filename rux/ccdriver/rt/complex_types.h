/* _Complex for the port: the driver puts these types and rt/complex.h ahead of a preprocessed unit that uses it, and
   ccast turns the operators on them into calls (ccast/expr.rux, "_Complex"). The structs are passed and returned as
   the ABI passes the complex types. */
struct __ftl_cdbl { double re; double im; };
struct __ftl_cflt { float re; float im; };
typedef struct __ftl_cdbl __ftl_cd_t;
typedef struct __ftl_cflt __ftl_cf_t;
