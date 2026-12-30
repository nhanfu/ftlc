CHAR_MIN CHAR_MAX WCHAR_MIN WCHAR_MAX PTHREAD_STACK_MIN ULONG_MAX
#if CHAR_MIN == -128
a1
#endif
#if CHAR_MAX == 127
a2
#endif
#if WCHAR_MIN == -2147483647 - 1
a3
#endif
#if WCHAR_MAX == 2147483647
a4
#endif
#if PTHREAD_STACK_MIN == 16384
a5
#endif
#ifdef ULONG_MAX
a6
#endif
#if defined(LOG_ERR) || defined(BYTE_ORDER) || defined(FLT_EVAL_METHOD)
a7
#endif
#if BYTE_ORDER == 1234
a8
#endif
#if ULONG_MAX == -1
a9
#endif
#if ULONG_MAX > 0
a10
#endif
