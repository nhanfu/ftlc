#ifndef _CXX_STDARG_H
#define _CXX_STDARG_H
typedef char *va_list;
#define va_start(ap, last) ((void)((ap) = __ftl_va))
#define va_end(ap) ((void)(ap))
#define va_copy(dst, src) ((void)((dst) = (src)))
#define va_arg(ap, type) (*(type *)(((ap) += (sizeof(type) + 7) / 8 * 8) - (sizeof(type) + 7) / 8 * 8))
#endif
#undef __need___va_list
