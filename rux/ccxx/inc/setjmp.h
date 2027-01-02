// <setjmp.h> for the Rux front end
#ifndef FTL_RUX_SETJMP_H
#define FTL_RUX_SETJMP_H
typedef long jmp_buf[25];
typedef long sigjmp_buf[25];
extern "C" {
int _setjmp(long *env);
void longjmp(long *env, int value);
int __sigsetjmp(long *env, int savemask);
void siglongjmp(long *env, int value);
}
#define setjmp(env) _setjmp(env)
#define sigsetjmp(env, savemask) __sigsetjmp(env, savemask)
#endif
