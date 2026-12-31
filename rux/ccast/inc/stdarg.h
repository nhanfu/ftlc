#ifndef _STDARG_H
#define _STDARG_H
#ifndef _VA_LIST_DEFINED
#define _VA_LIST_DEFINED
typedef char *__gnuc_va_list;
typedef __gnuc_va_list va_list;
#endif
#define va_start(ap, last) ((void)((ap) = __ftl_va))
#define va_end(ap) ((void)(ap))
#define va_copy(dst, src) ((void)((dst) = (src)))
#define va_arg(ap, type) (*(type *)(((ap) += (sizeof(type) + 7) / 8 * 8) - (sizeof(type) + 7) / 8 * 8))
#endif
#undef __need___va_list
