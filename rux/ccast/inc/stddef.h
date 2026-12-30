#ifndef _STDDEF_H
#define _STDDEF_H
#endif
#ifndef _SIZE_T_DEFINED
#define _SIZE_T_DEFINED
typedef unsigned long size_t;
#endif
#ifndef _PTRDIFF_T_DEFINED
#define _PTRDIFF_T_DEFINED
typedef long ptrdiff_t;
#endif
#ifndef _WCHAR_T_DEFINED
#define _WCHAR_T_DEFINED
typedef int wchar_t;
#endif
#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef __max_align_t_defined
#define __max_align_t_defined
typedef struct { unsigned long __a; } max_align_t;
#endif
#undef __need_size_t
#undef __need_ptrdiff_t
#undef __need_wchar_t
#undef __need_NULL
#ifndef offsetof
#define offsetof(type, member) ((size_t)&(((type *)0)->member))
#endif
