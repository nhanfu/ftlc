#ifndef _STDARG_H
#define _STDARG_H
#ifndef _VA_LIST_DEFINED
#define _VA_LIST_DEFINED
typedef struct __va_list_tag *__gnuc_va_list;
typedef __gnuc_va_list va_list;
#endif
#endif
#undef __need___va_list
